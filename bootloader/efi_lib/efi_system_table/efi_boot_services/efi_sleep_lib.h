#pragma once
#include "efi_defs_lib.h"

// ===== STALL ====
typedef
EFI_STATUS
(EFIAPI *EFI_STALL) (
  IN UINTN                Microseconds
);