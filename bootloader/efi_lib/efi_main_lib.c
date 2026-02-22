#include "efi_main_lib.h"

EFI_SYSTEM_TABLE* g_system_table_pointer; //the global varaible containg the pointer

EFI_STATUS EFIAPI save_system_table_p(EFI_SYSTEM_TABLE* system_table_pointer) { //saves the system table in a global variable to be used by all library functions
    g_system_table_pointer = system_table_pointer;
    return 0;
}; 

EFI_STATUS EFIAPI print(CHAR16* string_p ) { // takes in a pointer to a string (the compiler is the one responsible for turing the literal (L"string") into the format needed)
    return g_system_table_pointer->ConOut->OutputString(g_system_table_pointer->ConOut, string_p);
};

CHAR16 EFIAPI read_key(){
    EFI_INPUT_KEY INPUT_KEY;
    if (g_system_table_pointer->ConIn->ReadKeyStroke(g_system_table_pointer->ConIn,&INPUT_KEY) != 0){
        return 0;
    };
    return INPUT_KEY.UnicodeChar;
};

EFI_STATUS EFIAPI sleep(UINTN seconds){ //sleeps x seconds
    return g_system_table_pointer->BootServices->Stall(seconds*100000);
};

EFI_STATUS EFIAPI sleep_microseconds(UINTN microseconds){ //sleeps x microseconds | note: it was wrong in the previous version
    return g_system_table_pointer->BootServices->Stall(microseconds);
};