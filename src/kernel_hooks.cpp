#include "generated/default/xmd_pch.h"

#include <cstring>

#include <rex/system/xam/user_profile.h>
#include <rex/system/xio.h>
#include <rex/system/xtypes.h>

extern "C" void __imp__KeBugCheckEx(PPCContext& ctx, uint8_t* base) {
  (void)base;
  REXKRNL_WARN(
      "KeBugCheckEx: code=0x{:08X} p1=0x{:08X} p2=0x{:08X} p3=0x{:08X} p4=0x{:08X} (suppressed)",
      ctx.r3.u32, ctx.r4.u32, ctx.r5.u32, ctx.r6.u32, ctx.r7.u32);
}

extern "C" void __imp__KeBugCheck(PPCContext& ctx, uint8_t* base) {
  (void)base;
  REXKRNL_WARN("KeBugCheck: code=0x{:08X} (suppressed) LR=0x{:08X}", ctx.r3.u32,
               static_cast<uint32_t>(ctx.lr));
}

extern "C" void __imp__XamContentGetDefaultDevice(PPCContext& ctx, uint8_t* base) {
  (void)base;
  ctx.r3.u64 = 0x00000001;
}

extern "C" void __imp__XamUserReadProfileSettings(PPCContext& ctx, uint8_t* base) {
  (void)base;
  using rex::system::xam::UserProfile;
  using rex::system::xam::X_USER_PROFILE_SETTING;

  const uint32_t user_index = ctx.r4.u32;
  const uint32_t setting_count = ctx.r7.u32;
  const uint32_t setting_ids_ptr = ctx.r8.u32;
  const uint32_t buffer_size_ptr = ctx.r10.u32;
  const uint32_t buffer = REX_LOAD_U32(ctx.r1.u32 + 0x30 + 8 * 4);
  const uint32_t overlapped = REX_LOAD_U32(ctx.r1.u32 + 0x30 + 9 * 4);

  struct X_USER_READ_PROFILE_SETTINGS {
    rex::be<uint32_t> setting_count;
    rex::be<uint32_t> settings_ptr;
  };

  uint32_t result = 0;
  if (setting_count < 1 || setting_count > 32 || buffer_size_ptr == 0) {
    result = 0x57;
  } else {
    uint32_t needed_size =
        sizeof(X_USER_READ_PROFILE_SETTINGS) + setting_count * sizeof(X_USER_PROFILE_SETTING);
    for (uint32_t i = 0; i < setting_count; ++i) {
      const uint32_t id = REX_LOAD_U32(setting_ids_ptr + i * 4);
      const uint32_t key_type = (id >> 28) & 0xF;
      if (key_type == static_cast<uint32_t>(UserProfile::Setting::Type::WSTRING) ||
          key_type == static_cast<uint32_t>(UserProfile::Setting::Type::BINARY)) {
        needed_size += (id >> 16) & 0xFFF;
      }
    }

    auto* mem = REX_KERNEL_MEMORY();
    if (buffer == 0 || REX_LOAD_U32(buffer_size_ptr) < needed_size) {
      *mem->TranslateVirtual<rex::be<uint32_t>*>(buffer_size_ptr) = needed_size;
      result = 0x7A;
    } else {
      mem->Zero(buffer, needed_size);
      auto* out_header = mem->TranslateVirtual<X_USER_READ_PROFILE_SETTINGS*>(buffer);
      out_header->setting_count = setting_count;
      out_header->settings_ptr = mem->HostToGuestVirtual(&out_header[1]);
      auto* out_setting = reinterpret_cast<X_USER_PROFILE_SETTING*>(out_header + 1);
      for (uint32_t i = 0; i < setting_count; ++i, ++out_setting) {
        out_setting->from = 0;
        out_setting->unk04 = 0;
        out_setting->user_index = user_index;
        out_setting->setting_id = REX_LOAD_U32(setting_ids_ptr + i * 4);
        out_setting->unk14 = 0;
        std::memset(out_setting->data_bytes, 0, sizeof(out_setting->data));
      }
    }
  }

  if (overlapped) {
    auto* ovl = REX_KERNEL_MEMORY()->TranslateVirtual<rex::system::XAM_OVERLAPPED*>(overlapped);
    ovl->result = result;
    ovl->extended_error = 0;
    ovl->length = 0;
    result = 0x3E5;
  }
  ctx.r3.u64 = result;
}
