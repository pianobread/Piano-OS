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
    CHAR16 ASCII_buffer[21] = {0};                                     // to allocate : log10(2^bit_num-1) + null terminator (it has to be rounded up)
    // CHAR16 temp_buffer[21];
    
    for (UINT8 i = 0; i < 19 ; i++){
        ASCII_buffer[i] = value % 10 + 48;
        value  = value / 10;
        if (value == 0){
            break;
        }
    }

    // for (UINT8 i = 0; i < 19 ; i++){
    //     ASCii_buffer[i] = temp_buffer[20-i];
    // }
    ASCII_buffer[20] = 0;
    return print(ASCII_buffer);
};


/*
who could have thought turning an 8 byte unsigned number to ascii is that hard just knowing 
how much to allocate took me a long time using summation formula and other ideas to find max and do the

time taken 9:23 to 11:46 (~2.5h)
*/
