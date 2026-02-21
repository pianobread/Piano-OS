#include "efi_main_lib.h"

EFI_STATUS EFIAPI print(EFI_SYSTEM_TABLE* system_table_p, CHAR16* string_p ) {
    return system_table_p->ConOut->OutputString(system_table_p->ConOut, string_p);
};