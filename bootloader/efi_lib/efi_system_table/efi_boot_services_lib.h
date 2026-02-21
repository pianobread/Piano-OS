#pragma once
#include "efi_defs_lib.h"
#include "efi_boot_services/efi_protocol_lib.h"

 typedef struct {
    UINTN                          not_added_yet_1[40];
    EFI_LOCATE_PROTOCOL            LocateProtocol;         // EFI 1.1+
    UINTN                          not_added_yet_2[6];
  } EFI_BOOT_SERVICES;