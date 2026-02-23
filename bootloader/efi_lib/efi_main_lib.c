#include "efi_main_lib.h"

EFI_SYSTEM_TABLE* g_system_table_pointer; //the global varaible containg the pointer
EFI_GRAPHICS_OUTPUT_PROTOCOL* GOP_pointer;

struct global_graphics_info_struct global_graphics_info;  // self defined in gop



EFI_STATUS EFIAPI save_system_table_p(EFI_SYSTEM_TABLE* system_table_pointer) { //saves the system table in a global variable to be used by all library functions
    g_system_table_pointer = system_table_pointer;
    return 0;
}; 

// -------- console ------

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

// -------- sleep ----------

EFI_STATUS EFIAPI sleep(UINTN seconds){ //sleeps x seconds
    return g_system_table_pointer->BootServices->Stall(seconds*1000000); //i previuosly forgot a zero
};

EFI_STATUS EFIAPI sleep_microseconds(UINTN microseconds){ //sleeps x microseconds
    return g_system_table_pointer->BootServices->Stall(microseconds);
};

// ------ graphics -------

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
    EFI_PHYSICAL_ADDRESS   frame_base  = global_graphics_info.framebuffer_base;
    UINTN                  width       = global_graphics_info.HorizontalResolution;
    UINTN                  height      = global_graphics_info.VerticalResolution;
    UINTN                  pitch       = global_graphics_info.PixelsPerScanLine;

    if (x >= width || y >= height){                                                     //safety check
        return 1;                                                                       // TODO : find the proper efi status code
    };

    *((UINT32*)(frame_base + (pitch * y + x) * 32)) = color;
    return 0;
}

UINT32 EFIAPI rgb_to_hex(UINT8 r ,UINT8 b, UINT8 g){
    return ((UINT32)(r << 24))|((UINT32)(b << 16))|((UINT32)(g << 8))| 0000; // they are in this order becuase cpu's have something called little endain where the order of bytes is reversed
}


// TODO consider spliting up this code into multiple c files like i did with headers