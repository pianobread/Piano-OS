.RECIPEPREFIX = >

.PHONY : all clean bootloader install disk signed

#___________ configs _____________

LIBS_DIR    = libs

BUILD_DIR   = build

BIN_DIR     = bin

BOOT_DIR    = bootloader

#___________ makefiles ___________

BOOT_MAKE    =  make_boot.mk

#_________ main __________

all: bootloader

signed: all
signed: SIGN_FLAG = 1


disk: all
# qemu: all disk
# > qemu-system-x86_64 -bios /usr/share/ovmf/OVMF.fd -drive format=raw,file=fat:rw:./disk/efi -net none # what even is wrong i tried it in the terminal


install:
> ./scripts/efi_setup/install_efi.sh -f ./bin/BOOTX64.efi -n "MY OS" -p "~/desktop/scripts/UEFI/install_efi.ps1"


bootloader:
> @$(MAKE) -C $(BOOT_DIR) -f $(BOOT_MAKE) all \
> BUILD_DIR=../$(BUILD_DIR)                   \
> BIN_DIR=../$(BIN_DIR)/$(BOOT_DIR)           \
> LIBS_DIR=../$(LIBS_DIR)                     \
> SIGN_FLAG=$(SIGN_FLAG)

clean:
> @$(MAKE) -C $(BOOT_DIR) -f $(BOOT_MAKE) clean


#_______________ disk _______________
 
DISK_EFI  = disk/efi/boot/BOOTX64.efi
START_NSH = disk/efi/startup.nsh

disk  : $(DISK_EFI) | $(START_NSH)

$(START_NSH):
> @mkdir -p disk/efi/boot
> echo "FS0:\EFI\BOOT\BOOTX64.efi" > $(START_NSH)

$(DISK_EFI): bootloader
> @mkdir -p disk/efi/boot
> @cp $(BIN_DIR)/bootloader/bootloader.efi $(DISK_EFI)