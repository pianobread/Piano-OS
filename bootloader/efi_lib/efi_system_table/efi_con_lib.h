#pragma once
#include "efi_defs_lib.h"

// ======== INPUT =========
typedef struct EFI_SIMPLE_TEXT_INPUT_PROTOCOL EFI_SIMPLE_TEXT_INPUT_PROTOCOL;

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
// EFI_EVENT                             WaitForKey;
} EFI_SIMPLE_TEXT_INPUT_PROTOCOL;


// ======== OUTPUT =========
typedef struct EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL;

typedef
EFI_STATUS
(EFIAPI *EFI_TEXT_RESET) (
 IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL          *This,
 IN BOOLEAN                                  ExtendedVerification
);

typedef
EFI_STATUS
(EFIAPI *EFI_TEXT_STRING) (
 IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL          *This,
 IN CHAR16                                   *String
);

typedef
EFI_STATUS
(EFIAPI *EFI_TEXT_CLEAR_SCREEN)(
   IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL        *This
);



typedef struct EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL {
 EFI_TEXT_RESET                           Reset;
 EFI_TEXT_STRING                          OutputString;
 
 void* /*EFI_TEXT_TEST_STRING   */        TestString;
 void* /*EFI_TEXT_QUERY_MODE    */        QueryMode;
 void* /*EFI_TEXT_SET_MODE      */        SetMode;
 void* /*EFI_TEXT_SET_ATTRIBUTE */        SetAttribute;

 EFI_TEXT_CLEAR_SCREEN                    ClearScreen;
 /*
 EFI_TEXT_SET_CURSOR_POSITION             SetCursorPosition;
 EFI_TEXT_ENABLE_CURSOR                   EnableCursor;
 SIMPLE_TEXT_OUTPUT_MODE                  *Mode;
 */
} EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL;
