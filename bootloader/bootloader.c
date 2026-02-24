// library quick test

#include "efi_lib/efi_main_lib.h"

EFI_STATUS EFIAPI uefi_main(EFI_HANDLE handle, EFI_SYSTEM_TABLE* system_table_p){
    save_system_table_p(system_table_p);
    print(L"hello uefi\r\n");
    // print(L"input: "); 

    // CHAR16 input_buffer[30]; 
    // volatile UINTN i = 0;
    // while (i < 29) {
    //     sleep_microseconds(200);
    //     CHAR16 key = read_key();

    //     if (key == 0) {
    //         continue; // no key yet in that case
    //     };

    //     input_buffer[i] = key;
    //     CHAR16 temp_buffer[2] = {input_buffer[i],L'\0'};
        
    //     print(temp_buffer);
    //     i+= 1;
    // };
    // input_buffer[i+1] = L'\0' ;
    // print(L"\r\n"); 
    // print(input_buffer); 

    //sleep(30);
    locate_gop();
    get_graphics_info();
    UINT32 color = rgb_to_hex(255,100,1);
    for (UINTN i=0;i< 1000;i++){
        for (UINTN j=0; j < 1000; j++){
            set_pixel(i,j,color);
            //sleep_microseconds(200);
        }
    }
    print(L"gop code finished and the error didn't go away");
    sleep(30);
    
    return 0;
}
