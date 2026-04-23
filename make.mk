.RECIPEPREFIX = >

.PHONY : all clean bootloader install

#___________ configs _____________

BOOT_DIR    = bootloader

#___________ makefiles ___________

BOOT_MAKE    =  make_boot.mk

#_________ main __________


all: bootloader

install:
> ./scripts/efi_setup/install_efi.sh -f ./bin/BOOTX64.efi -n "MY OS" -p "~/desktop/scripts/UEFI/install_efi.ps1"


bootloader:
> @$(MAKE) -C $(BOOT_DIR) -f $(BOOT_MAKE) all

clean:
> @$(MAKE) -C $(BOOT_DIR) -f $(BOOT_MAKE) clean

