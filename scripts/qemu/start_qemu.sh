#!/usr/bin/env bash

# Default value (optional)
path="../../disk"

# Parse arguments
while getopts "p:" opt; do
    case "$opt" in
        p) path="$OPTARG" ;;
        *) echo "Usage: $0 -p <path>"; exit 1 ;;
    esac
done

# Ensure path was provided
if [[ -z "$path" ]]; then
    echo "Error: missing required -p <path>"
    exit 1
fi

qemu-system-x86_64 -bios /usr/share/ovmf/OVMF.fd -drive format=raw,file=fat:rw:"$path"/efi -net none