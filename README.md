# Piano-OS

Piano-OS is an early-stage x86_64 UEFI operating system project focused on building a small, reusable EFI helper library and validating core bootloader behavior.

## Current Scope

The codebase currently demonstrates:

- Booting through a custom `uefi_main` entrypoint.
- Saving and reusing the EFI system table globally.
- Basic console output and keyboard input helpers.
- Timer-based sleep helpers (seconds and microseconds).
- Graphics Output Protocol (GOP) discovery and framebuffer metadata capture.
- Direct pixel plotting and simple RGB color packing.

## Repository Structure

- `bootloader/bootloader.c` – test boot application that exercises the EFI library.
- `bootloader/efi_lib/` – custom EFI library headers and implementation.
- `bootloader/make_boot.mk` – build rules for producing `bootloader.efi`.
- `docs/` – project documentation, including progress summaries.

## Build

From the repository root:

```bash
cd bootloader
make -f make_boot.mk
```

This builds a UEFI application artifact:

- `bootloader/bootloader.efi`

## What the Bootloader Currently Does

The current `uefi_main` flow:

1. Saves the incoming `EFI_SYSTEM_TABLE` pointer.
2. Prints `hello uefi` to the firmware console.
3. Locates GOP and captures framebuffer/resolution information.
4. Draws a 1000x1000 region using a packed RGB color.
5. Prints a completion message and sleeps before exit.

## Progress Notes

A full milestone-oriented summary is available at:

- [`docs/work-done-summary.md`](docs/work-done-summary.md)
