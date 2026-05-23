#pragma once
#include "efi_base.h"
#include "efi_guids/efi_gop_guid.h"

// =========== STRUCTs ===========
typedef struct EFI_GRAPHICS_OUTPUT_PROTOCOL EFI_GRAPHICS_OUTPUT_PROTOCOL;

typedef enum {
  PixelRedGreenBlueReserved8BitPerColor,
  PixelBlueGreenRedReserved8BitPerColor,
  PixelBitMask,
  PixelBltOnly,
  PixelFormatMax
} EFI_GRAPHICS_PIXEL_FORMAT;

typedef struct {
  UINT32              RedMask;
  UINT32              GreenMask;
  UINT32              BlueMask;
  UINT32              ReservedMask;
} EFI_PIXEL_BITMASK;

typedef struct {
 UINT32                    Version;
 UINT32                    HorizontalResolution;
 UINT32                    VerticalResolution;
 EFI_GRAPHICS_PIXEL_FORMAT PixelFormat;
 EFI_PIXEL_BITMASK         PixelInformation;
 UINT32                    PixelsPerScanLine;
} EFI_GRAPHICS_OUTPUT_MODE_INFORMATION;

typedef EFI_STATUS(EFIAPI *EFI_GRAPHICS_OUTPUT_PROTOCOL_QUERY_MODE) (
  IN EFI_GRAPHICS_OUTPUT_PROTOCOL              *This,
  IN UINT32                                    ModeNumber,
  OUT UINTN                                    *SizeOfInfo,
  OUT EFI_GRAPHICS_OUTPUT_MODE_INFORMATION     **Info
);

typedef struct {
  UINT32                                    MaxMode;
  UINT32                                    Mode;
  EFI_GRAPHICS_OUTPUT_MODE_INFORMATION      *Info;
  UINTN                                     SizeOfInfo;
  EFI_PHYSICAL_ADDRESS                      FrameBufferBase;
  UINTN                                     FrameBufferSize;
} EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE;


 typedef EFI_STATUS(EFIAPI *EFI_GRAPHICS_OUTPUT_PROTOCOL_SET_MODE) (
  IN EFI_GRAPHICS_OUTPUT_PROTOCOL                *This,
  IN UINT32                                      ModeNumber
 );

typedef void* EFI_GRAPHICS_OUTPUT_PROTOCOL_BLT; //shortcut just don't derefrence it since it is just a void*

typedef struct EFI_GRAPHICS_OUTPUT_PROTOCOL {
  EFI_GRAPHICS_OUTPUT_PROTOCOL_QUERY_MODE     fn QueryMode;
  EFI_GRAPHICS_OUTPUT_PROTOCOL_SET_MODE       fn SetMode;
  EFI_GRAPHICS_OUTPUT_PROTOCOL_BLT            fn Blt;           //defined right above as void pointer(void*)
  EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE             *Mode;
} EFI_GRAPHICS_OUTPUT_PROTOCOL;





// ====== self defined ====

/* |----64----||----64----||--32--||--32--||--32--|

it is the struct meant to hold all the info needed for drawing to screen */
struct global_graphics_info_struct {
  EFI_PHYSICAL_ADDRESS    framebuffer_base;
  UINTN                   size_of_buffer;
  UINT32                  HorizontalResolution;
  UINT32                  VerticalResolution;
  UINT32                  PixelsPerScanLine;
};
