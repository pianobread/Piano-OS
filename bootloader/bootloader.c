// library quick test

#include "efi_lib/efi_main_lib.h"

EFI_STATUS EFIAPI uefi_main(EFI_HANDLE handle, EFI_SYSTEM_TABLE* system_table_p){
    save_system_table_p(system_table_p);
    print(L"hello uefi\n");
    print(L"input: "); 

    CHAR16 input_buffer[30]; 
    volatile UINTN i = 0;
    while (i < 29) {
        sleep_microseconds(2);
        CHAR16 key = read_key();

        if (key == 0) {
            continue; // no key yet in that case
        };

        input_buffer[i] = key;
        i+= 1;
    };
    input_buffer[29] = L'\0';

    print(input_buffer); 

    sleep(30);
    
    return 0;
}
