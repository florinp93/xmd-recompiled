#include "generated/default/xmd_pch.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

namespace {

LONG WINAPI GuestAccessViolationLogger(PEXCEPTION_POINTERS ep) {
  if (ep->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) {
    return EXCEPTION_CONTINUE_SEARCH;
  }
  const uint64_t fault_addr = ep->ExceptionRecord->ExceptionInformation[1];
  if (fault_addr < 0x100000000ull || fault_addr >= 0x1E0000000ull) {
    return EXCEPTION_CONTINUE_SEARCH;
  }
  const auto* c = ep->ContextRecord;
  REXCPU_WARN("VEH: guest access violation at 0x{:08X} (host 0x{:016X})",
              static_cast<uint32_t>(fault_addr - 0x100000000ull), fault_addr);
  REXCPU_WARN("VEH: RIP=0x{:016X} RSP=0x{:016X} RBP=0x{:016X}", c->Rip, c->Rsp, c->Rbp);
  REXCPU_WARN("VEH: RCX=0x{:016X} RDX=0x{:016X} R8=0x{:016X} R9=0x{:016X}", c->Rcx, c->Rdx, c->R8,
              c->R9);
  HMODULE module = nullptr;
  GetModuleHandleExA(
      GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
      reinterpret_cast<LPCSTR>(c->Rip), &module);
  if (module) {
    const uint64_t module_base = reinterpret_cast<uint64_t>(module);
    REXCPU_WARN("VEH: module base=0x{:016X} RVA=0x{:016X}", module_base, c->Rip - module_base);
  }
  return EXCEPTION_CONTINUE_SEARCH;
}

struct Installer {
  Installer() { AddVectoredExceptionHandler(1, GuestAccessViolationLogger); }
} installer;

}
