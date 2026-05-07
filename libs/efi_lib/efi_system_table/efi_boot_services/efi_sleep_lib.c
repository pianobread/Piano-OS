#include "efi_main_lib.h"

EFI_STATUS EFIAPI sleep(UINTN seconds){ //sleeps x seconds
    return g_system_table_pointer->BootServices->Stall(seconds*1000000); //i previuosly forgot a zero
};

EFI_STATUS EFIAPI sleep_microseconds(UINTN microseconds){ //sleeps x microseconds
    return g_system_table_pointer->BootServices->Stall(microseconds);
};
