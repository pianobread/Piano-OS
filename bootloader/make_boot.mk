.RECIPEPREFIX = >

CC = x86_64-w64-mingw32-gcc
CFLAGS = -fshort-wchar -mno-red-zone -ffreestanding -fno-stack-protector -Wall -Wextra -Iefi_lib
LDFLAGS = -nostdlib -nodefaultlibs -nostartfiles -Wl,--entry=uefi_main -Wl,--subsystem,10 

CFILES = bootloader efi_lib/efi_main_lib
OBJ = $(CFILES:%=%.o)

all: bootloader.efi

bootloader.efi: $(OBJ)
> $(CC) $(OBJ) $(LDFLAGS) -o $@

%.o: %.c
> $(CC) $(CFLAGS) -c $< -o $@

clean:
> rm -f $(OBJ) bootloader.efi

# it infact didn't work last time so i decided i am just asking 
# someone else instead of writing it myself
