#pragma once
#include "efi_system_table_lib.h"
#include "protocols/gop/efi_gop_lib.h"
#include "efi_defs_lib.h"
#include "efi_guids_lib.h"

extern EFI_SYSTEM_TABLE* g_system_table_pointer;
extern struct global_graphics_info_struct global_graphics_info;



EFI_STATUS EFIAPI save_system_table_p(EFI_SYSTEM_TABLE* system_table_pointer);

// -------- console ------- (efi_system_table)
// the p is an abrevaition of "pointer"

CHAR16     EFIAPI read_key();
UINT8      EFIAPI input(CHAR16* input_buffer , UINT8 size_of_buffer);
EFI_STATUS EFIAPI print(CHAR16* string_p );
EFI_STATUS EFIAPI print_UINTN(UINTN value);
EFI_STATUS EFIAPI clear_console();

// -------- sleep ---------- (efi_system_table/efi_boot_services)
EFI_STATUS EFIAPI sleep(UINTN seconds);              // sleeps the specified number of second
EFI_STATUS EFIAPI sleep_microseconds(UINTN microseconds); // sleeps the specified number of microsecond

// ------ graphics --------- (protocols/gop)

EFI_STATUS EFIAPI locate_gop();
EFI_STATUS EFIAPI get_graphics_info();
EFI_STATUS EFIAPI set_pixel(UINTN x ,UINTN y, UINT32 color);
EFI_STATUS EFIAPI draw_rectangle(UINTN x ,UINTN y, UINTN rec_width, UINTN rec_height , UINT32 color);
UINT32     EFIAPI rgb_to_hex(UINT8 r ,UINT8 g, UINT8 b);