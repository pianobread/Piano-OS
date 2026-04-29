// library quick test

#include "efi_lib/efi_main_lib.h"

EFI_STATUS EFIAPI uefi_main(EFI_HANDLE handle, EFI_SYSTEM_TABLE* system_table_p){
    save_system_table_p(system_table_p);
    clear_console();

    locate_gop();
    get_graphics_info();

    UINT32 color = rgb_to_hex(0,0,0);
    draw_rectangle(0,0,1920,1200,color);
    
    print(L"\r\nhorizontal resolution : ");
    print_UINTN(global_graphics_info.HorizontalResolution);

    print(L"\r\nvertical resolution : ");
    print_UINTN(global_graphics_info.VerticalResolution);

    print(L"\r\nvertical resolution : ");
    print_UINTN(global_graphics_info.PixelsPerScanLine);

    // for(UINTN i = 0; i < 709551616; i++){
    //     clear_console();
    //     print_UINTN(i);
    //     sleep(5);
    // };

    sleep(30);
    
    return 0;
}
