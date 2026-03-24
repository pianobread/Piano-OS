# Piano-OS

Small UEFI bootloader experiment written in C.

## Project layout

- `bootloader/` - UEFI entrypoint and EFI helper library sources.
- `bin/` - build outputs (generated):
  - `bootloader.efi` - linked UEFI application.
  - `esp/EFI/BOOT/BOOTX64.EFI` - boot path used by UEFI firmware/QEMU.
- `build/` - object files (generated).
- `Dockerfile` - reproducible build environment for the toolchain.

## Prerequisites

### Option A (recommended): Docker for reproducible builds

- Docker Engine 24+.

Build inside Docker:

```bash
make docker-build
```

This builds a pinned image and runs `make build` inside the container.

### Option B: Native toolchain

Install:

- `make`
- `x86_64-w64-mingw32-gcc` (cross-compiler for UEFI PE/COFF output)
- For running in VM: `qemu-system-x86_64` and `ovmf`

Example packages on Debian/Ubuntu:

```bash
sudo apt-get install -y make gcc-mingw-w64-x86-64 qemu-system-x86 ovmf
```

## Build

```bash
make build
```

Artifacts will be organized under `bin/` and `build/`.

## Run in QEMU (UEFI)

```bash
make run
```

`make run` will:

1. Build the EFI binary.
2. Copy `OVMF_VARS.fd` to `bin/OVMF_VARS.fd` for writable firmware state.
3. Boot QEMU using `bin/esp` as a FAT drive containing `EFI/BOOT/BOOTX64.EFI`.

### If OVMF is installed in a different path

Override paths on the command line:

```bash
make run OVMF_CODE=/path/to/OVMF_CODE.fd OVMF_VARS_TEMPLATE=/path/to/OVMF_VARS.fd
```

## Cleanup

```bash
make clean
```

Removes generated objects and EFI outputs.
