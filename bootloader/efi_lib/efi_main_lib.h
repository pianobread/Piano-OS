/* To do :
1- properrly define the required parts 
2- make sure i deleted the void pointers that are in important parts
*/

#include "efi_system_table_lib.h"
#include "efi_gop_lib.h"
#include "efi_defs_lib.h"
#include "efi_guids_lib.h"

extern EFI_SYSTEM_TABLE* system_table_pointer;


EFI_STATUS EFIAPI save_system_table_p(EFI_SYSTEM_TABLE* system_table_pointer);

// -------- console ------
// the p is an abrevaition of "pointer" and it takes a pointer and prints to console

EFI_STATUS EFIAPI print(CHAR16* string_p );
CHAR16 EFIAPI read_key();

// -------- sleep ----------
EFI_STATUS EFIAPI sleep(UINTN seconds);              // sleeps the specified number of second
EFI_STATUS EFIAPI sleep_microseconds(UINTN seconds); // sleeps the specified number of microsecond

// ------ graphics -------

EFI_STATUS EFIAPI locate_gop();
EFI_STATUS EFIAPI get_graphics_info();
EFI_STATUS EFIAPI set_pixel(UINTN x ,UINTN y, UINT32 color);
UINT32     EFIAPI rgb_to_hex(UINT8 r ,UINT8 b, UINT8 g);