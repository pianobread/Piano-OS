# Piano-OS

## Prerequisites

make docker-build

This builds a pinned image and runs `make build` inside the container.

Artifacts will be organized under `bin/` and `build/`

### If OVMF is installed in a different path
Override paths on the command line:

make run OVMF_CODE=/path/to/OVMF_CODE.fd OVMF_VARS_TEMPLATE=/path/to/OVMF_VARS.fd

## Cleanup
make clean
