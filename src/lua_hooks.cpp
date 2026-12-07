#include "generated/default/xmd_pch.h"

#include <vector>

namespace {

struct LuaThrow {
  uint32_t jmp_buf_addr;
};

std::vector<uint32_t>& ProtectedFrames() {
  static thread_local std::vector<uint32_t> frames;
  return frames;
}

}

REX_EXTERN(__imp__sub_82950120);
extern "C" void sub_82950120(PPCContext& ctx, uint8_t* base) {
  const uint32_t buf = ctx.r3.u32;
  auto& frames = ProtectedFrames();
  for (auto it = frames.rbegin(); it != frames.rend(); ++it) {
    if (*it == buf) {
      throw LuaThrow{buf};
    }
  }
  REXCPU_WARN("Lua: guest longjmp to unprotected buffer 0x{:08X} LR=0x{:08X}", buf,
              static_cast<uint32_t>(ctx.lr));
  __imp__sub_82950120(ctx, base);
}

extern "C" void sub_826A55D8(PPCContext& ctx, uint8_t* base) {
  const PPCContext saved = ctx;
  const uint32_t L = ctx.r3.u32;
  const uint32_t f = ctx.r4.u32;
  const uint32_t ud = ctx.r5.u32;
  const uint32_t frame = saved.r1.u32 - 1472;
  const uint32_t lj = frame + 80;
  const uint32_t buf = lj + 16;
  const uint32_t status_addr = lj + 1360;

  REX_STORE_U32(saved.r1.u32 - 8, static_cast<uint32_t>(saved.lr));
  REX_STORE_U64(saved.r1.u32 - 16, saved.r31.u64);
  REX_STORE_U32(frame, saved.r1.u32);
  REX_STORE_U32(status_addr, 0);
  REX_STORE_U32(lj, REX_LOAD_U32(L + 80));
  REX_STORE_U32(L + 80, lj);

  auto& frames = ProtectedFrames();
  frames.push_back(buf);
  try {
    ctx.r1.u64 = frame;
    ctx.r3.u64 = L;
    ctx.r4.u64 = ud;
    ctx.ctr.u64 = f;
    ctx.lr = 0x826A5638;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  } catch (const LuaThrow& e) {
    if (e.jmp_buf_addr != buf) {
      frames.pop_back();
      throw;
    }
    ctx = saved;
  }
  frames.pop_back();

  REX_STORE_U32(L + 80, REX_LOAD_U32(lj));
  ctx.r3.u64 = REX_LOAD_U32(status_addr);
  ctx.r1.u64 = saved.r1.u64;
  ctx.r31.u64 = saved.r31.u64;
  ctx.lr = saved.lr;
}

extern "C" void sub_826A56F8(PPCContext& ctx, uint8_t* base);
extern "C" void sub_826A5F58(PPCContext& ctx, uint8_t* base);

namespace {

void LuaThrowError(PPCContext& ctx, uint8_t* base, uint32_t L, uint32_t status) {
  const uint32_t error_jmp = REX_LOAD_U32(L + 80);
  if (error_jmp) {
    REX_STORE_U32(error_jmp + 1360, status);
    ctx.r3.u64 = error_jmp + 16;
    ctx.r4.u64 = 1;
    sub_82950120(ctx, base);
  }
  REXCPU_WARN("Lua: error with no protected frame (L=0x{:08X} status={})", L, status);
  const uint32_t g = REX_LOAD_U32(L + 16);
  const uint32_t panic = g ? REX_LOAD_U32(g + 40) : 0;
  if (panic) {
    ctx.r3.u64 = L;
    ctx.lr = 0x826A1FDC;
    REX_CALL_INDIRECT_FUNC(panic);
  }
  ctx.r3.u64 = 0;
}

}

extern "C" void sub_826A1F90(PPCContext& ctx, uint8_t* base) {
  const uint32_t L = ctx.r3.u32;
  const uint64_t entry_r1 = ctx.r1.u64;
  ctx.r1.u64 = entry_r1 - 96;
  const uint32_t errfunc = REX_LOAD_U32(L + 84);
  if (errfunc != 0) {
    const uint32_t handler = REX_LOAD_U32(L + 28) + errfunc;
    if (REX_LOAD_U32(handler) != 6) {
      LuaThrowError(ctx, base, L, 5);
      ctx.r1.u64 = entry_r1;
      return;
    }
    uint32_t top = REX_LOAD_U32(L + 8);
    REX_STORE_U32(top, REX_LOAD_U32(top - 8));
    REX_STORE_U32(top + 4, REX_LOAD_U32(top - 4));
    REX_STORE_U32(top - 8, REX_LOAD_U32(handler));
    REX_STORE_U32(top - 4, REX_LOAD_U32(handler + 4));
    if (static_cast<int32_t>(REX_LOAD_U32(L + 24) - REX_LOAD_U32(L + 8)) <= 8) {
      const int32_t size = static_cast<int32_t>(REX_LOAD_U32(L + 32));
      ctx.r3.u64 = L;
      ctx.r4.u64 = static_cast<uint32_t>(size >= 1 ? size * 2 : size + 6);
      ctx.lr = 0x826A205C;
      sub_826A56F8(ctx, base);
    }
    top = REX_LOAD_U32(L + 8) + 8;
    REX_STORE_U32(L + 8, top);
    ctx.r3.u64 = L;
    ctx.r4.u64 = top - 16;
    ctx.r5.u64 = 1;
    ctx.lr = 0x826A2078;
    sub_826A5F58(ctx, base);
  }
  LuaThrowError(ctx, base, L, 1);
  ctx.r1.u64 = entry_r1;
}
