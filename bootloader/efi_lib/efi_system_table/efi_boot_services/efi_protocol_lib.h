#pragma once

# include "efi_defs_lib.h"

//it was supposed to be each group on their own in each file but since i have only 2 i am keeping them all here

// ==== LOCATE PROTOCOL ===
typedef
EFI_STATUS
(EFIAPI *EFI_LOCATE_PROTOCOL) (
  IN EFI_GUID                            *Protocol,
  IN void                                *Registration OPTIONAL,
  OUT void                               **Interface
);

// ===== STALL ====
typedef
EFI_STATUS
(EFIAPI *EFI_STALL) (
  IN UINTN                Microseconds
);