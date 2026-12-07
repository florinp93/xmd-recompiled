#include "generated/default/xmd_pch.h"

namespace {

thread_local bool g_loop_again = false;

}

extern "C" void sub_825CD4B8(PPCContext& ctx, uint8_t* base) {
  (void)ctx;
  (void)base;
  g_loop_again = true;
}

extern "C" void sub_825CDBC8(PPCContext& ctx, uint8_t* base);
extern "C" void sub_825CD678(PPCContext& ctx, uint8_t* base);
REX_EXTERN(__imp__sub_825CD3C0);
REX_EXTERN(__imp__sub_825CD4C0);

extern "C" void sub_825CD3C0(PPCContext& ctx, uint8_t* base) {
  const uint32_t entry_r1 = ctx.r1.u32;
  __imp__sub_825CD3C0(ctx, base);
  if (ctx.r1.u32 == entry_r1) {
    return;
  }
  const uint32_t frame = ctx.r1.u32;
  do {
    g_loop_again = false;
    ctx.r4.u64 = frame + 80;
    ctx.lr = 0x825CD4C0;
    sub_825CDBC8(ctx, base);
    __imp__sub_825CD4C0(ctx, base);
  } while (g_loop_again);
  g_loop_again = false;
  sub_825CD678(ctx, base);
}
