
// ============== Types =====================

#pragma once

#include "efi_status.h"                                     // has all the status codes now


typedef unsigned long long  UINTN;                          // 8 bytes
typedef unsigned long long  UINT64;                         // 8 bytes
typedef unsigned long       UINT32;                         // 4 bytes
typedef unsigned short      UINT16;                         // 2 bytes
typedef UINT16              CHAR16;                         // a 2 byte character (utf-16 i think)
typedef unsigned char       UINT8;                          // 1 byte
typedef UINT8               BOOLEAN;                        // 1 byte



typedef UINTN               EFI_STATUS;
typedef UINTN               EFI_PHYSICAL_ADDRESS;   // memory address type that is 8 bytes | note : i hope it isn't supposed to be a pointer
typedef UINT64              EFI_VIRTUAL_ADDRESS;
typedef void                *EFI_HANDLE;

typedef struct {
    UINT32  Data1;
    UINT16  Data2;
    UINT16  Data3;
    UINT8   Data4[8];
} EFI_GUID;
