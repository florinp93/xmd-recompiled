#include "generated/default/xmd_pch.h"

extern "C" void sub_8299AC58(PPCContext& ctx, uint8_t* base) {
  (void)base;
  REXCPU_WARN("sub_8299AC58: abort handler suppressed (r3=0x{:08X})", ctx.r3.u32);
}

extern "C" void sub_82766560(PPCContext& ctx, uint8_t* base) {
  (void)base;
  REXCPU_WARN("sub_82766560: GFC error handler suppressed (r3=0x{:08X})", ctx.r3.u32);
}

extern "C" void sub_8294B7F8(PPCContext& ctx, uint8_t* base) {
  (void)base;
  REXCPU_WARN("sub_8294B7F8: fatal error suppressed LR=0x{:08X} r3=0x{:08X} r4=0x{:08X}",
              static_cast<uint32_t>(ctx.lr), ctx.r3.u32, ctx.r4.u32);
  ctx.r3.u64 = 0;
}

extern "C" void sub_8294B9C0(PPCContext& ctx, uint8_t* base) {
  (void)base;
  const uint32_t old_r1 = REX_LOAD_U32(ctx.r1.u32 + 0);
  if (old_r1 < 0x1000 || old_r1 > 0xC0000000) {
    ctx.r3.u64 = 0;
    return;
  }
  const uint32_t saved_lr = REX_LOAD_U32(old_r1 - 8);
  ctx.r28.u64 = REX_LOAD_U64(old_r1 - 40);
  ctx.r29.u64 = REX_LOAD_U64(old_r1 - 32);
  ctx.r30.u64 = REX_LOAD_U64(old_r1 - 24);
  ctx.r31.u64 = REX_LOAD_U64(old_r1 - 16);
  REXCPU_WARN("sub_8294B9C0: fatal thunk unwound to LR=0x{:08X}", saved_lr);
  ctx.r1.u32 = old_r1;
  ctx.lr = saved_lr;
  ctx.r3.u64 = 1;
}

REX_EXTERN(__imp__sub_826A65D8);
extern "C" void sub_826A65D8(PPCContext& ctx, uint8_t* base) {
  const uint32_t table = ctx.r3.u32;
  if (table >= 0x1000) {
    const uint32_t bucket_header = REX_LOAD_U32(table + 16);
    if (bucket_header >= 0x1000 && bucket_header < 0xE0000000) {
      const uint32_t buckets = REX_LOAD_U32(bucket_header + 0);
      if (buckets >= 0x1000 && buckets < 0xE0000000) {
        __imp__sub_826A65D8(ctx, base);
        return;
      }
    }
  }
  ctx.r3.u64 = 0;
}
