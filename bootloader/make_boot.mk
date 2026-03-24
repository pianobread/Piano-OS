.RECIPEPREFIX = >

CC = x86_64-w64-mingw32-gcc
CFLAGS = -fshort-wchar -mno-red-zone -ffreestanding -fno-stack-protector -Wall -Wextra -Iefi_lib
LDFLAGS = -nostdlib -nodefaultlibs -nostartfiles -Wl,--entry=uefi_main -Wl,--subsystem,10

BIN_DIR ?= ../bin
BUILD_DIR ?= ../build
OBJ_DIR := $(BUILD_DIR)/bootloader
ESP_DIR := $(BIN_DIR)/esp/EFI/BOOT
TARGET_EFI := $(BIN_DIR)/bootloader.efi
BOOT_EFI := $(ESP_DIR)/BOOTX64.EFI

CFILES = bootloader.c efi_lib/efi_main_lib.c
OBJ = $(patsubst %.c,$(OBJ_DIR)/%.o,$(CFILES))

.PHONY: all clean

all: $(BOOT_EFI)

$(TARGET_EFI): $(OBJ)
> @mkdir -p $(BIN_DIR)
> $(CC) $(OBJ) $(LDFLAGS) -o $@

$(BOOT_EFI): $(TARGET_EFI)
> @mkdir -p $(ESP_DIR)
> cp $(TARGET_EFI) $(BOOT_EFI)

$(OBJ_DIR)/%.o: %.c
> @mkdir -p $(dir $@)
> $(CC) $(CFLAGS) -c $< -o $@

clean:
> rm -rf $(OBJ_DIR)
> rm -f $(TARGET_EFI)
> rm -f $(BOOT_EFI)
