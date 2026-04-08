.RECIPEPREFIX = >

.PHONY : all clean bootloader

#___________ configs _____________

BUILD_DIR   = build/bootloader/

BIN_DIR     = bin/

BOOT_DIR    = bootloader

#___________ makefiles ___________

BOOT_MAKE    =  make_boot.mk

#_________ main __________


all: bootloader


bootloader:
> @$(MAKE) -C $(BOOT_DIR) -f $(BOOT_MAKE) all

clean:
> @$(MAKE) -C $(BOOT_DIR) -f $(BOOT_MAKE) clean

