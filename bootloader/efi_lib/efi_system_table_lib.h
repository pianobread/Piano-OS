#pragma once

# include "efi_defs_lib.h"
# include "efi_system_table/efi_con_lib.h"
#include "efi_system_table/efi_boot_services_lib.h"

// ======== SYSTEM TABLE =========

typedef void* EFI_RUNTIME_SERVICES; // just for now it is void pointer so rember to come back and update this

typedef struct {
  UINTN                            OMITED_1[5];
  EFI_HANDLE                       ConsoleInHandle;
  EFI_SIMPLE_TEXT_INPUT_PROTOCOL   *ConIn;
  EFI_HANDLE                       ConsoleOutHandle;
  EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL  *ConOut;
  UINTN                            OMITED_2[2];
  EFI_RUNTIME_SERVICES             *RuntimeServices;
  EFI_BOOT_SERVICES                *BootServices;
  UINTN                             OMITED_3[3];
} EFI_SYSTEM_TABLE;
