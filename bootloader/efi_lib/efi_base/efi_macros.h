
// ============== Defines  ====================

#pragma once

#define EFIAPI                  // it is fine to delete it on x86-64 it is even macroed out
#define IN                      // not real code just readability 
#define OUT                     // not real code just readability
#define OPTIONAL                // used in efi function/struct definetions to show something is optional (not code)

#define fn                      // mainly going to be used to clarify something is a function in struct since ther isn't "()"
#define nullptr ((void*)0)

/*

    the rest of the efi status macros are in a seperate efi_status.h file

*/