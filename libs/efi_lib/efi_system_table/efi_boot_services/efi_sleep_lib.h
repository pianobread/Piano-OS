#pragma once
#include "efi_base.h"

// ===== STALL ====
typedef
EFI_STATUS
(EFIAPI *EFI_STALL) (
  IN UINTN                Microseconds
);