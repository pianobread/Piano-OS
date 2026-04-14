#include "efi_main_lib.h"

EFI_STATUS EFIAPI print(CHAR16* string_ptr ) { // takes in a pointer to a string (the compiler is the one responsible for turing the literal (L"string") into the format needed)
    return g_system_table_pointer->ConOut->OutputString(g_system_table_pointer->ConOut, string_ptr);
};

CHAR16 EFIAPI read_key(){
    EFI_INPUT_KEY INPUT_KEY;
    if (g_system_table_pointer->ConIn->ReadKeyStroke(g_system_table_pointer->ConIn,&INPUT_KEY) != 0){
        return 0;
    };
    return INPUT_KEY.UnicodeChar;
};