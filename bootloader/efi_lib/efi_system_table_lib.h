#pragma once

# include "efi_defs_lib.h"
# include "efi_system_table/efi_con_lib.h"
# include "efi_system_table/efi_boot_services_lib.h"

// ======== SYSTEM TABLE =========

typedef void* EFI_RUNTIME_SERVICES; // just for now it is void pointer so rember to come back and update this

typedef struct {
  UINTN                            hdr[3];          //EFI_TABLE_HEADER
  CHAR16                           *FirmwareVendor;
  UINT32                           FirmwareRevision;
  EFI_HANDLE                       ConsoleInHandle;
  EFI_SIMPLE_TEXT_INPUT_PROTOCOL   *ConIn;
  EFI_HANDLE                       ConsoleOutHandle;
  EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL  *ConOut;
  EFI_HANDLE                       StandardErrorHandle;
  EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL  *StdErr;
  EFI_RUNTIME_SERVICES             *RuntimeServices;
  EFI_BOOT_SERVICES                *BootServices;
  UINTN                            NumberOfTableEntries;
//EFI_CONFIGURATION_TABLE          *ConfigurationTable;
} EFI_SYSTEM_TABLE;
