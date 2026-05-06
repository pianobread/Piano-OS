// library quick test

#include "efi_lib/efi_main_lib.h"

EFI_STATUS EFIAPI uefi_main(EFI_HANDLE handle, EFI_SYSTEM_TABLE* system_table_p){
    save_system_table_p(system_table_p);
    clear_console();

    locate_gop();
    get_graphics_info();

    UINT32 screen_width  = global_graphics_info.HorizontalResolution;
    UINT32 screen_height = global_graphics_info.VerticalResolution;
    UINT32 screen_pitch  = global_graphics_info.PixelsPerScanLine;

    UINT32 color = rgb_to_hex(0,0,0);
    draw_rectangle(0,0,screen_width,screen_height,color);
    
    print(L"\r\n horizontal resolution : ");
    print_UINTN(screen_width);

    print(L"\r\n vertical resolution : ");
    print_UINTN(screen_height);

    print(L"\r\n pitch : ");
    print_UINTN(screen_pitch);

    // for(UINTN i = 0; i < 709551616; i++){
    //     clear_console();
    //     print_UINTN(i);
    //     sleep(5);
    // };

    sleep(30);
    
    return 0;
}
