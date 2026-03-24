# Piano-OS

Small UEFI bootloader experiment written in C.

## Project layout

- `bootloader/` - UEFI entrypoint and EFI helper library sources.
- `bin/` - build outputs (generated):
  - `bootloader.efi` - linked UEFI application.
  - `esp/EFI/BOOT/BOOTX64.EFI` - boot path used by UEFI firmware/QEMU.
- `build/` - object files (generated).
- `Dockerfile` - reproducible build + run environment (toolchain + QEMU + OVMF).

## Prerequisites

### Option A (recommended): Docker for reproducible builds

- Docker Engine 24+.

Build artifacts in Docker:

```bash
make docker-build
```

Run in QEMU inside Docker:

```bash
make docker-run
```

> `docker-run` uses software emulation by default (no KVM passthrough).

### Option B: Native toolchain

Install:

- `make`
- `x86_64-w64-mingw32-gcc` (cross-compiler for UEFI PE/COFF output)
- `qemu-system-x86_64`
- `ovmf`

Example packages on Debian/Ubuntu:

```bash
sudo apt-get install -y make gcc-mingw-w64-x86-64 qemu-system-x86 ovmf
```

## Build

```bash
make build
```

Artifacts are organized under `bin/` and `build/`.

## Run in QEMU (UEFI)

```bash
make run
```

`make run` will:

1. Build the EFI binary.
2. Auto-detect OVMF firmware files from common modern locations.
3. Copy vars firmware to `bin/OVMF_VARS.fd` (writable local copy).
4. Boot QEMU using `bin/esp` as a FAT drive containing `EFI/BOOT/BOOTX64.EFI`.

### OVMF path auto-detection

The run target checks these pairs in order:

1. `/usr/share/OVMF/OVMF_CODE_4M.fd` + `/usr/share/OVMF/OVMF_VARS_4M.fd`
2. `/usr/share/OVMF/OVMF_CODE.fd` + `/usr/share/OVMF/OVMF_VARS.fd`
3. `/usr/share/edk2/x64/OVMF_CODE.4m.fd` + `/usr/share/edk2/x64/OVMF_VARS.4m.fd`
4. `/usr/share/edk2-ovmf/x64/OVMF_CODE.fd` + `/usr/share/edk2-ovmf/x64/OVMF_VARS.fd`

You can always override manually:

```bash
make run OVMF_CODE=/path/to/OVMF_CODE.fd OVMF_VARS_TEMPLATE=/path/to/OVMF_VARS.fd
```

## Useful targets

```bash
make help
```

## Cleanup

```bash
make clean
```

Removes generated objects and EFI outputs.
