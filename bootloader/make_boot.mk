CC = x86_64-w64-mingw32-gcc
CFLAGS = -fshort-wchar -mno-red-zone -ffreestanding -fno-stack-protector -Wall -Wextra
LDFLAGS = -nostdlib -Wl,--entry=main -Wl,--subsystem=efi_application

Cfiles = bootloader efi_main_lib

all: bootloader.efi
	CC $(CFLAGS) $(Cfiles).o $(LDFLAGS) -o bootloader.efi  

bootloader.efi: $(Cfiles).o
	CC $(CFLAGS) $(Cfiles).c $(LDFLAGS) -o $(Cfiles).o



# hopefull it might work this time around?
