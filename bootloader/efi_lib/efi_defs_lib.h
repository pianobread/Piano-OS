#pragma once

// ============== defines  ====================
#define EFIAPI   // no clue what it is yet  but it is fine to delete it is even macroed out
#define IN       // not real code just readability 
#define OUT      // not real code just readability
#define OPTIONAL // self implied i guess
#define nullptr ((void*)0)

// ============== type def =====================
typedef unsigned long long  UINTN;    // 8 bytes
typedef unsigned long       UINT32;   // 4 bytes
typedef unsigned short      UINT16;   // 2 bytes
typedef UINT16              CHAR16;   // a 2 byte character (utf-16 i think)
typedef unsigned char       UINT8;    // 1 byte
typedef UINT8               BOOLEAN;



typedef UINTN               EFI_STATUS;             // an 8 bytes value
typedef UINTN              EFI_PHYSICAL_ADDRESS;   // memory address type that is 8 bytes | note : i hope it isn't supposed to be a pointer
typedef UINTN               EFI_HANDLE;

typedef struct {
    UINT32  Data1;
    UINT16  Data2;
    UINT16  Data3;
    UINT8   Data4[8];
} EFI_GUID;
