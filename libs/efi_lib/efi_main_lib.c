#include "efi_main_lib.h"

EFI_SYSTEM_TABLE* g_system_table_pointer; //the global varaible containg the pointer


EFI_STATUS EFIAPI save_system_table_p(EFI_SYSTEM_TABLE* system_table_pointer) { //saves the system table in a global variable to be used by all library functions
    g_system_table_pointer = system_table_pointer;
    return 0;
}; 