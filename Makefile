.RECIPEPREFIX = >

BIN_DIR := bin
BUILD_DIR := build
BOOTLOADER_MAKEFILE := bootloader/make_boot.mk

DOCKER_IMAGE ?= piano-os-build:latest

OVMF_CODE ?= /usr/share/OVMF/OVMF_CODE.fd
OVMF_VARS_TEMPLATE ?= /usr/share/OVMF/OVMF_VARS.fd
OVMF_VARS := $(BIN_DIR)/OVMF_VARS.fd

.PHONY: help build clean run docker-image docker-build

help:
> @echo "Targets:"
> @echo "  make build         Build EFI binaries into ./bin"
> @echo "  make run           Run the bootloader in QEMU (requires OVMF + qemu-system-x86_64)"
> @echo "  make clean         Remove build outputs"
> @echo "  make docker-image  Build Docker image with pinned build dependencies"
> @echo "  make docker-build  Build artifacts in Docker for reproducibility"

build:
> $(MAKE) -C bootloader -f $(notdir $(BOOTLOADER_MAKEFILE)) BIN_DIR=../$(BIN_DIR) BUILD_DIR=../$(BUILD_DIR)

$(OVMF_VARS):
> @mkdir -p $(BIN_DIR)
> cp $(OVMF_VARS_TEMPLATE) $(OVMF_VARS)

run: build $(OVMF_VARS)
> qemu-system-x86_64 \
> 	-machine q35,accel=kvm:tcg \
> 	-m 512M \
> 	-drive if=pflash,format=raw,readonly=on,file=$(OVMF_CODE) \
> 	-drive if=pflash,format=raw,file=$(OVMF_VARS) \
> 	-drive format=raw,file=fat:rw:$(BIN_DIR)/esp

clean:
> $(MAKE) -C bootloader -f $(notdir $(BOOTLOADER_MAKEFILE)) clean BIN_DIR=../$(BIN_DIR) BUILD_DIR=../$(BUILD_DIR)
> rm -f $(OVMF_VARS)

docker-image:
> docker build -t $(DOCKER_IMAGE) .

docker-build: docker-image
> docker run --rm -v "$(CURDIR):/workspace/Piano-OS" -w /workspace/Piano-OS $(DOCKER_IMAGE) make build
