#include "efi_main_lib.h"

// ___________ Input _____________

CHAR16 EFIAPI read_key(){
    EFI_INPUT_KEY INPUT_KEY;
    if (g_system_table_pointer->ConIn->ReadKeyStroke(g_system_table_pointer->ConIn,&INPUT_KEY) != 0){
        return 0;
    };
    return INPUT_KEY.UnicodeChar;
};

UINT8 EFIAPI input(CHAR16* input_buffer , UINT8 size_of_buffer){
/*
    takes in a buffer pointer as well as its size to stores user input + null char
    and returns the number of letters inputed
*/
    UINT8 i = 0;
    while (i < size_of_buffer-2) {
        sleep_microseconds(200);
        CHAR16 key = read_key();

        if (key == 0) {
            continue; // no key yet in that case
        };

        input_buffer[i] = key;
        CHAR16 typing_buffer[2] = {input_buffer[i],L'\0'};
        
        print(typing_buffer);
        i+= 1;

        if (key == '\r' || key == '\n'){
            break;
        }
    };
    input_buffer[i] = L'\0';
    return i;
};

// ___________ output ___________

EFI_STATUS EFIAPI print(CHAR16* string_ptr ) { // takes in a pointer to a string (the compiler is the one responsible for turing the literal (L"string") into the format needed)
    return g_system_table_pointer->ConOut->OutputString(g_system_table_pointer->ConOut, string_ptr);
};


EFI_STATUS EFIAPI clear_console(){
    return g_system_table_pointer->ConOut->ClearScreen(g_system_table_pointer->ConOut);
};

EFI_STATUS EFIAPI print_UINTN(UINTN value){
/*
    takes in a number (UINTN) and turns it into ascii characters in a buffer,
    adds a null terminator then calls print with the buffer
*/

    //  log10(2^bit_num-1) + null terminator = 20 + 1 (it has to be rounded up)

    
    enum {buffer_size = 21};                                          // from what i read this should work and be cleaner than these ugly macros
    CHAR16 ASCII_buffer[buffer_size] = {0}; 

    if (value == 0){
        return print(L"0");
    };
    
    // translation to ascii chars
    UINT8 total_digits = 0;
    for(UINT8 i = 2; i < buffer_size ; i++){                          // starts at 2 so it skips past the index 20 (null terminator)
        ASCII_buffer[buffer_size-i] = value % 10 + L'0'; 
        value  = value / 10;
        if (value == 0){
            total_digits = i;
            break;
        }
    }

    // the index to print starting from
    UINT8 number_start_index = buffer_size-total_digits;

    return print(ASCII_buffer+number_start_index);
};