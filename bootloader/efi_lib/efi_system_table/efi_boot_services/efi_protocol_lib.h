#pragma once

# include "efi_defs_lib.h"

typedef
EFI_STATUS
(EFIAPI *EFI_LOCATE_PROTOCOL) (
  IN EFI_GUID                            *Protocol,
  IN void                                *Registration OPTIONAL,
  OUT void                               **Interface
 );
