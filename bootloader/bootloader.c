// library quick test

#include "efi_lib/efi_main_lib.h"

EFI_STATUS EFIAPI uefi_main(EFI_HANDLE handle, EFI_SYSTEM_TABLE* system_table_p){
    save_system_table_p(system_table_p);
    print(L"hello uefi");

    CHAR16 input_buffer[30]; 
    volatile UINTN i = 0;
    while (i < 29) {
        CHAR16 key = read_key();

        if (key == 0) {
            continue; // no key yet
        };

        input_buffer[i] = key;
        i+= 1;
    };
    input_buffer[29] = L'\0'; // semicolons are so bothersome

    print(input_buffer); // i doubt it will work this easily but i am going to try nonetheless
    // turns out i should just give the array name itself instead of the refrence for some reason but i am going to look into it

    for(i = 0; i < 1000000 ; i++) // 1000 should be enough to see the output | no it wasn't 
    {
        i = i;
    };
    
    return 0;
}
