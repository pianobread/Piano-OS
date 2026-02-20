/* !!!!!!!!!!!!! to do !!!!!!!!!!!!!!!
1- properrly define the required parts 
2- make sure i deleted the void pointers that are in important parts
3- check whether ACPI_TABLE_GUID is supposed to be a pointer or not (defines section)
4- split this file into smaller parts like gop.h console.h etc

-  (minor)   things done in this version:
1- fixed a typo int the GOP protocol where protocol was protcol

2- clariyied that UINT8 is an unsigned char instead of it possibly being interpreted as a signed one somehow 
i have no clue how c could do that but an extra word won't hurt 
*/

// ============== defines  ====================
#define EFIAPI // no clue what it is yet  but it is fine to delete it is even macroed out
#define IN     // not real code just readability 
#define OUT    // not real code just readability

// gop

#define EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID \
 {0x9042a9de,0x23dc,0x4a38,\
  {0x96,0xfb,0x7a,0xde,0xd0,0x80,0x51,0x6a}}

// acpi

#define EFI_ACPI_TABLE_GUID \
{0x8868e871,0xe4f1,0x11d3,\
{0xbc,0x22,0x00,0x80,0xc7,0x3c,0x88,0x81}}

#define EFI_ACPI_20_TABLE_GUID EFI_ACPI_TABLE_GUID

#define ACPI_TABLE_GUID \
{0xeb9d2d30,0x2d88,0x11d3,\
{0x9a,0x16,0x00,0x90,0x27,0x3f,0xc1,0x4d}}

#define ACPI_10_TABLE_GUID ACPI_TABLE_GUID //check whether this is supposed to be a pointer or not

// memory

#define EFI_MEMORY_ATTRIBUTES_TABLE_GUID \
  {0xdcfa911d, 0x26eb, 0x469f, \
    {0xa2, 0x20, 0x38, 0xb7, 0xdc, 0x46, 0x12, 0x20}}

// ============== type def =====================
typedef unsigned long long  UINTN;    // 8 bytes
typedef unsigned long       UINT32;   // 4 bytes
typedef unsigned short      UINT16;   // 2 bytes
typedef UINT16              CHAR16;   // a 2 byte character (utf-16 i think)
typedef unsigned char       UINT8;    // 1 byte
typedef UINT8               BOOLEAN;


typedef UINTN               EFI_STATUS;             // an 8 bytes value
typedef UINTN               EFI_PHYSICAL_ADDRESS;   // memory address type that is 8 bytes
typedef UINTN               EFI_HANDLE;


// ----------structs------------


// graphics output protocol (GOP)
typedef struct EFI_GRAPHICS_OUTPUT_PROTCOL EFI_GRAPHICS_OUTPUT_PROTOCOL;

typedef struct {
  UINT32                                    MaxMode;
  UINT32                                    Mode;
  EFI_GRAPHICS_OUTPUT_MODE_INFORMATION      *Info;
  UINTN                                     SizeOfInfo;
  EFI_PHYSICAL_ADDRESS                      FrameBufferBase;
  UINTN                                     FrameBufferSize;
} EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE;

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

 typedef EFI_STATUS(EFIAPI *EFI_GRAPHICS_OUTPUT_PROTOCOL_SET_MODE) (
  IN EFI_GRAPHICS_OUTPUT_PROTOCOL                *This,
  IN UINT32                                      ModeNumber
 );

typedef void* EFI_GRAPHICS_OUTPUT_PROTOCOL_BLT; //shortcut just don't derefrence it since it is just a void*

typedef struct EFI_GRAPHICS_OUTPUT_PROTOCOL {
  EFI_GRAPHICS_OUTPUT_PROTOCOL_QUERY_MODE     QueryMode;
  EFI_GRAPHICS_OUTPUT_PROTOCOL_SET_MODE       SetMode;
  EFI_GRAPHICS_OUTPUT_PROTOCOL_BLT            Blt; //defined right above as void pointer(void*)
  EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE           *Mode;
} EFI_GRAPHICS_OUTPUT_PROTOCOL;

// INPUT AND OUTPUT :

//--- INPUT --------------
typedef struct {
 UINT16                             ScanCode;
 CHAR16                             UnicodeChar;
} EFI_INPUT_KEY;

typedef
EFI_STATUS
(EFIAPI *EFI_INPUT_RESET) (
 IN EFI_SIMPLE_TEXT_INPUT_PROTOCOL                 *This,
 IN BOOLEAN                                        ExtendedVerification
);

typedef
EFI_STATUS
(EFIAPI *EFI_INPUT_READ_KEY) (
 IN EFI_SIMPLE_TEXT_INPUT_PROTOCOL              *This,
 OUT EFI_INPUT_KEY                              *Key
);

typedef struct EFI_SIMPLE_TEXT_INPUT_PROTOCOL {
 EFI_INPUT_RESET                       Reset;
 EFI_INPUT_READ_KEY                    ReadKeyStroke;
 void* /*EFI_EVENT*/                             WaitForKey;
} EFI_SIMPLE_TEXT_INPUT_PROTOCOL;

// ----- OUTPUT ---------------
typedef
EFI_STATUS
(EFIAPI *EFI_TEXT_RESET) (
 IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL       *This,
 IN BOOLEAN                               ExtendedVerification
);

typedef
EFI_STATUS
(EFIAPI *EFI_TEXT_STRING) (
 IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL    *This,
 IN CHAR16                             *String
);

typedef struct _EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL {
 EFI_TEXT_RESET                           Reset;
 EFI_TEXT_STRING                          OutputString;
 /*
 EFI_TEXT_TEST_STRING                     TestString;
 EFI_TEXT_QUERY_MODE                      QueryMode;
 EFI_TEXT_SET_MODE                        SetMode;
 EFI_TEXT_SET_ATTRIBUTE                   SetAttribute;
 EFI_TEXT_CLEAR_SCREEN                    ClearScreen;
 EFI_TEXT_SET_CURSOR_POSITION             SetCursorPosition;
 EFI_TEXT_ENABLE_CURSOR                   EnableCursor;
 SIMPLE_TEXT_OUTPUT_MODE                  *Mode;
 */
} EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL;

// SYSTEM TABLE
typedef void* EFI_RUNTIME_SERVICES; // just for now it is void pointer so rember to come back and update this
typedef void* EFI_BOOT_SERVICES; // just for now it is void pointer so rember to come back and update this
typedef struct {
  UINTN                            OMITED_1[5];
  EFI_HANDLE                       ConsoleInHandle;
  EFI_SIMPLE_TEXT_INPUT_PROTOCOL   *ConIn;
  EFI_HANDLE                       ConsoleOutHandle;
  EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL  *ConOut;
  UINTN                            OMITED_2[2];
  EFI_RUNTIME_SERVICES             *RuntimeServices;
  EFI_BOOT_SERVICES                *BootServices;
  UINTN                             OMITED_3[3];
} EFI_SYSTEM_TABLE;
