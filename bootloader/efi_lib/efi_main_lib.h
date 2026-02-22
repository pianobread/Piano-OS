/* To do :
1- properrly define the required parts 
2- make sure i deleted the void pointers that are in important parts
3- move all the headers into one lib file
*/

#include "efi_system_table_lib.h"
#include "efi_gop_lib.h"
#include "efi_defs_lib.h"
#include "efi_guids_lib.h"

extern EFI_SYSTEM_TABLE* system_table_pointer;

// the p is an abrevaition of "pointer"

EFI_STATUS EFIAPI save_system_table_p(EFI_SYSTEM_TABLE* system_table_pointer);

// -------- console ------
EFI_STATUS EFIAPI print(CHAR16* string_p );
CHAR16 EFIAPI read_key();



// EFI_STATUS EFIAPI locate_framebuffer(CHAR16* string_p);