.RECIPEPREFIX = >

BIN_DIR := bin
BUILD_DIR := build
BOOTLOADER_MAKEFILE := bootloader/make_boot.mk

DOCKER_IMAGE ?= piano-os-build:latest

# Optional manual overrides. If unset, `make run` auto-detects known distro paths.
OVMF_CODE ?=
OVMF_VARS_TEMPLATE ?=
OVMF_VARS := $(BIN_DIR)/OVMF_VARS.fd

.PHONY: help build clean run docker-image docker-build docker-run

help:
> @echo "Targets:"
> @echo "  make build         Build EFI binaries into ./bin"
> @echo "  make run           Run the bootloader in QEMU (auto-detects OVMF paths)"
> @echo "  make clean         Remove build outputs"
> @echo "  make docker-image  Build Docker image with pinned dependencies"
> @echo "  make docker-build  Build artifacts in Docker for reproducibility"
> @echo "  make docker-run    Run QEMU in Docker (software emulation, no KVM passthrough)"

build:
> $(MAKE) -C bootloader -f $(notdir $(BOOTLOADER_MAKEFILE)) BIN_DIR=../$(BIN_DIR) BUILD_DIR=../$(BUILD_DIR)

run: build
> @mkdir -p $(BIN_DIR)
> @set -eu; \
> code="$(OVMF_CODE)"; \
> vars="$(OVMF_VARS_TEMPLATE)"; \
> if [ -z "$$code" ] || [ -z "$$vars" ]; then \
>   for pair in \
>     /usr/share/OVMF/OVMF_CODE_4M.fd:/usr/share/OVMF/OVMF_VARS_4M.fd \
>     /usr/share/OVMF/OVMF_CODE.fd:/usr/share/OVMF/OVMF_VARS.fd \
>     /usr/share/edk2/x64/OVMF_CODE.4m.fd:/usr/share/edk2/x64/OVMF_VARS.4m.fd \
>     /usr/share/edk2-ovmf/x64/OVMF_CODE.fd:/usr/share/edk2-ovmf/x64/OVMF_VARS.fd; do \
>     c=$${pair%%:*}; v=$${pair##*:}; \
>     if [ -f "$$c" ] && [ -f "$$v" ]; then code="$$c"; vars="$$v"; break; fi; \
>   done; \
> fi; \
> if [ -z "$$code" ] || [ -z "$$vars" ]; then \
>   echo "Could not find OVMF firmware files."; \
>   echo "Set OVMF_CODE=/path/to/code.fd and OVMF_VARS_TEMPLATE=/path/to/vars.fd"; \
>   exit 1; \
> fi; \
> cp "$$vars" "$(OVMF_VARS)"; \
> echo "Using OVMF code: $$code"; \
> echo "Using OVMF vars template: $$vars"; \
> qemu-system-x86_64 \
>   -machine q35,accel=kvm:tcg \
>   -m 512M \
>   -drive if=pflash,format=raw,readonly=on,file="$$code" \
>   -drive if=pflash,format=raw,file="$(OVMF_VARS)" \
>   -drive format=raw,file=fat:rw:$(BIN_DIR)/esp

clean:
> $(MAKE) -C bootloader -f $(notdir $(BOOTLOADER_MAKEFILE)) clean BIN_DIR=../$(BIN_DIR) BUILD_DIR=../$(BUILD_DIR)
> rm -f $(OVMF_VARS)

docker-image:
> docker build -t $(DOCKER_IMAGE) .

docker-build: docker-image
> docker run --rm -v "$(CURDIR):/workspace/Piano-OS" -w /workspace/Piano-OS $(DOCKER_IMAGE) make build

docker-run: docker-image
> docker run --rm -it -v "$(CURDIR):/workspace/Piano-OS" -w /workspace/Piano-OS $(DOCKER_IMAGE) make run
