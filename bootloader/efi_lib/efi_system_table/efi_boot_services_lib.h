#pragma once
#include "efi_defs_lib.h"
#include "efi_boot_services/efi_protocol_lib.h"
#include "efi_boot_services/efi_sleep_lib.h"

typedef struct {
  UINTN                          not_added_yet_1[31];
  EFI_STALL                      Stall;                 // EFI 1.0+
  UINTN                          not_added_yet_2[8];
  EFI_LOCATE_PROTOCOL            LocateProtocol;         // EFI 1.1+
  UINTN                          not_added_yet_3[6];
} EFI_BOOT_SERVICES;

/*
i was thinking of adding the real one and just using alot of void pointers for unuesed ones but
now that i thought about it that is too much since i am not going to use 90% of them
*/