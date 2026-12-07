#include "frame_rate_hooks.h"

#include "generated/default/xmd_pch.h"

#include <chrono>
#include <mutex>

#include <rex/cvar.h>

REXCVAR_DEFINE_BOOL(xmd_log_fps, false, "XMD",
                    "Log average FPS and worst frame time once per second");

namespace frame_rate {
namespace {

using Clock = std::chrono::steady_clock;

struct Stats {
  std::mutex mutex;
  uint64_t count = 0;
  Clock::time_point window_start{};
  Clock::time_point last{};
  uint32_t window_frames = 0;
  double window_worst_ms = 0;
  double fps = 0;
  double avg_ms = 0;
};

Stats& GetStats() {
  static Stats stats;
  return stats;
}

void Tick() {
  auto& s = GetStats();
  const auto now = Clock::now();
  std::lock_guard<std::mutex> lock(s.mutex);
  if (++s.count == 1) {
    s.window_start = now;
    s.last = now;
    return;
  }
  const double dt = std::chrono::duration<double, std::milli>(now - s.last).count();
  s.last = now;
  ++s.window_frames;
  if (dt > s.window_worst_ms) {
    s.window_worst_ms = dt;
  }
  const double elapsed = std::chrono::duration<double, std::milli>(now - s.window_start).count();
  if (elapsed < 1000.0) {
    return;
  }
  s.fps = s.window_frames * 1000.0 / elapsed;
  s.avg_ms = elapsed / s.window_frames;
  if (REXCVAR_GET(xmd_log_fps)) {
    REXCPU_WARN("FPS: {:.1f} avg {:.2f} ms worst {:.2f} ms", s.fps, s.avg_ms, s.window_worst_ms);
  }
  s.window_start = now;
  s.window_frames = 0;
  s.window_worst_ms = 0;
}

}

rex::ui::FrameStats GuestFrameStats() {
  auto& s = GetStats();
  std::lock_guard<std::mutex> lock(s.mutex);
  rex::ui::FrameStats out;
  out.fps = s.fps;
  out.frame_time_ms = s.avg_ms;
  out.frame_count = s.count;
  return out;
}

}

REX_EXTERN(__imp__sub_82738208);
extern "C" void sub_82738208(PPCContext& ctx, uint8_t* base) {
  frame_rate::Tick();
  __imp__sub_82738208(ctx, base);
}
