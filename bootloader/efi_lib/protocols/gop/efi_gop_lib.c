#include "../../efi_main_lib.h"

EFI_GRAPHICS_OUTPUT_PROTOCOL* GOP_pointer;
struct global_graphics_info_struct global_graphics_info;

EFI_STATUS EFIAPI locate_gop(){
    EFI_GUID gop_guid = EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID;
    return g_system_table_pointer->BootServices->LocateProtocol(&gop_guid,nullptr,(void**)&GOP_pointer);// getting the graphics protocol struct pointer which contains the needed info
}

EFI_STATUS EFIAPI get_graphics_info(){
    if (GOP_pointer == nullptr){
        return 1; // TODO : find the proper efi status code
    };
    global_graphics_info.framebuffer_base     = GOP_pointer->Mode->FrameBufferBase;              // storing the buffer base
    global_graphics_info.size_of_buffer       = GOP_pointer->Mode->FrameBufferSize;              // storing the size of buffer
    global_graphics_info.HorizontalResolution = GOP_pointer->Mode->Info->HorizontalResolution;   // storing the horizontal reselution
    global_graphics_info.VerticalResolution   = GOP_pointer->Mode->Info->VerticalResolution;     // storing the vertical reselution
    global_graphics_info.PixelsPerScanLine    = GOP_pointer->Mode->Info->PixelsPerScanLine;      // storing the pixel per scanline
    return 0;
}

EFI_STATUS EFIAPI set_pixel(UINTN x, UINTN y, UINT32 color){
    UINT32*  frame_base  = (UINT32*) global_graphics_info.framebuffer_base; //i should cast the value from the struct appearantly
    UINTN    width       = global_graphics_info.HorizontalResolution;
    UINTN    height      = global_graphics_info.VerticalResolution;
    UINTN    pitch       = global_graphics_info.PixelsPerScanLine;

    if (x >= width || y >= height){                                                     //safety check
        return 1;                                                                       // TODO : find the proper efi status code
    };

    frame_base[pitch * y + x] = color; //an better and easier method i found online that is part of the solution for gop's error
    return 0;
}

EFI_STATUS EFIAPI draw_rectangle(UINTN x ,UINTN y, UINTN rec_width, UINTN rec_height , UINT32 color){
    UINT32*  frame_base  = (UINT32*) global_graphics_info.framebuffer_base;
    UINTN    width       = global_graphics_info.HorizontalResolution;
    UINTN    height      = global_graphics_info.VerticalResolution;
    UINTN    pitch       = global_graphics_info.PixelsPerScanLine;

    if (x + rec_width > width || y + rec_height > height){ 
        return 1;                                                                       
    };

    for (UINTN i = x; i < rec_width + x  ; i++){
        for (UINTN j = y; j < rec_height + y ; j++){
            frame_base[pitch * j + i] = color;
        };
    };

    return 0;
}


/*
currently doesn't check the actaul pixel format whether it is bgr or rgb and i made it pack the bits as 0xAA BB GG RR (alpha blue green red 32 bit per color)
*/
UINT32 EFIAPI rgb_to_hex(UINT8 r ,UINT8 g, UINT8 b){
    return ((UINT32)b << 16) | ((UINT32)g << 8) | (UINT32)r;   // why did i even write the 0x0000 before since red and green will end up there anyway
}