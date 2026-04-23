#!/usr/bin/env bash
# install_efi.sh — Stage 1 (runs in WSL)
# Usage: ./install_efi.sh -f <efi_binary> -n <boot_name> [-d <efi_dest_path>] [-p <ps1_win_path>]
#
#   -f  Path to the signed EFI binary (WSL path)
#   -n  Boot option label shown in UEFI firmware menu
#   -d  Destination path inside the EFI partition
#       (default: EFI\custom\bootx64.efi)
#   -p  Windows path to install_efi.ps1 — use this when the script is on a
#       network/remote location that requires signing; point it at a local
#       signed copy instead

set -euo pipefail

usage() {
    echo "Usage: $0 -f <efi_binary> -n <boot_name> [-d <efi_dest_path>] [-p <ps1_win_path>]"
    echo "  -f  Path to signed EFI binary (WSL path)"
    echo "  -n  Boot option label shown in UEFI menu"
    echo "  -d  Destination inside EFI partition (default: EFI\\custom\\bootx64.efi)"
    echo "  -p  Windows path to install_efi.ps1 (default: same dir as this script)"
    exit 1
}

EFI_BINARY=""
BOOT_NAME=""
EFI_DEST="EFI\\custom\\bootx64.efi"
PS_SCRIPT_OVERRIDE=""

while getopts ":f:n:d:p:" opt; do
    case $opt in
        f) EFI_BINARY="$OPTARG" ;;
        n) BOOT_NAME="$OPTARG" ;;
        d) EFI_DEST="$(echo "$OPTARG" | tr '/' '\\')" ;;
        p) PS_SCRIPT_OVERRIDE="$OPTARG" ;;
        *) usage ;;
    esac
done

[[ -z "$EFI_BINARY" || -z "$BOOT_NAME" ]] && usage

EFI_BINARY="$(realpath "$EFI_BINARY")"
[[ -f "$EFI_BINARY" ]] || { echo "ERROR: File not found: $EFI_BINARY"; exit 1; }

WIN_BINARY="$(wslpath -w "$EFI_BINARY")"

if [[ -n "$PS_SCRIPT_OVERRIDE" ]]; then
    PS_SCRIPT="$PS_SCRIPT_OVERRIDE"
else
    SCRIPT_DIR="$(dirname "$(realpath "$0")")"
    PS_SCRIPT="$(wslpath -w "$SCRIPT_DIR/install_efi.ps1")"
fi

echo "=== EFI Installer — Stage 1 (WSL) ==="
echo "  Binary   : $EFI_BINARY"
echo "  Win path : $WIN_BINARY"
echo "  EFI dest : $EFI_DEST"
echo "  Label    : $BOOT_NAME"
echo "  PS script: $PS_SCRIPT"
echo ""
echo "Launching elevated PowerShell for Stage 2..."

CMD="& '${PS_SCRIPT}' -BinaryPath '${WIN_BINARY}' -EfiDest '${EFI_DEST}' -BootName '${BOOT_NAME}'"
ENCODED=$(printf '%s' "$CMD" | iconv -t utf-16le | base64 -w 0)

powershell.exe -Command "
    Start-Process powershell \`
        -Verb RunAs \`
        -Wait \`
        -ArgumentList '-NoExit', '-EncodedCommand', '$ENCODED'
"

echo ""
echo "Stage 2 finished. Check the elevated PowerShell window for details."
