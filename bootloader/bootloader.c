// library quick test

#include "efi_lib/efi_main_lib.h"

EFI_STATUS EFIAPI uefi_main(EFI_HANDLE handle, EFI_SYSTEM_TABLE* system_table_p){
    save_system_table_p(system_table_p);
    print(L"hello uefi");

    CHAR16 input_buffer[30];
    volatile i = 0;
    while (i < 29) {
        CHAR16 key = read_key();

        if (key == 0) {
            continue; // no key yet
        };

        input_buffer[i] = key;
        i+= 1;
    };
    input_buffer[30] = L'\0'; // semicolons are so bothersome

    // TODO : printing back 


    for(i = 0; i < 10000 ; i++) // 1000 should be enough to see the output
    {
        i = i;
    };
    
    return 0;
}
