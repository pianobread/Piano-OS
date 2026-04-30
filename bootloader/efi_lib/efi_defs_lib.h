#pragma once
#include "efi_status.h" // has all the status codes now

// ============== defines  ====================
#define EFIAPI   // it is fine to delete it on x86-64 it is even macroed out
#define IN       // not real code just readability 
#define OUT      // not real code just readability
#define OPTIONAL
#define nullptr ((void*)0)

// ============== type def =====================
typedef unsigned long long  UINTN;    // 8 bytes
typedef unsigned long long  UINT64;
typedef unsigned long       UINT32;   // 4 bytes
typedef unsigned short      UINT16;   // 2 bytes
typedef UINT16              CHAR16;   // a 2 byte character (utf-16 i think)
typedef unsigned char       UINT8;    // 1 byte
typedef UINT8               BOOLEAN;



//typedef UINTN               EFI_STATUS;             // moved to the efi status header
typedef UINTN               EFI_PHYSICAL_ADDRESS;   // memory address type that is 8 bytes | note : i hope it isn't supposed to be a pointer
typedef UINT64              EFI_VIRTUAL_ADDRESS;
typedef void                *EFI_HANDLE;

typedef struct {
    UINT32  Data1;
    UINT16  Data2;
    UINT16  Data3;
    UINT8   Data4[8];
} EFI_GUID;
