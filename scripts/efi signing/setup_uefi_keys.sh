#!/usr/bin/env bash

# claude made these 2 efi signing scripts not me i was planing on doing it myself but it isn't really needed

# =============================================================================
# setup_uefi_keys.sh
# Moves ~/UEFI_KEYS to /root/UEFI_KEYS and installs the efi-sign tool.
# Must be run as root (or via sudo).
# =============================================================================

set -euo pipefail

# ── Colour helpers ────────────────────────────────────────────────────────────
RED='\033[0;31m'; GREEN='\033[0;32m'; YELLOW='\033[1;33m'; CYAN='\033[0;36m'; NC='\033[0m'
info()    { echo -e "${CYAN}[INFO]${NC}  $*"; }
success() { echo -e "${GREEN}[OK]${NC}    $*"; }
warn()    { echo -e "${YELLOW}[WARN]${NC}  $*"; }
die()     { echo -e "${RED}[ERROR]${NC} $*" >&2; exit 1; }

# ── Root check ────────────────────────────────────────────────────────────────
[[ $EUID -eq 0 ]] || die "Run this script with sudo or as root."

# ── Locate source folder ──────────────────────────────────────────────────────
# Resolve the real (non-root) user who called sudo
REAL_USER="${SUDO_USER:-$USER}"
REAL_HOME=$(getent passwd "$REAL_USER" | cut -d: -f6)
SRC="${REAL_HOME}/UEFI_KEYS"
DST="/root/UEFI_KEYS"

[[ -d "$SRC" ]] || die "Source folder not found: $SRC"

# ── Move the folder ───────────────────────────────────────────────────────────
if [[ -d "$DST" ]]; then
    warn "$DST already exists — merging with rsync (existing files kept)."
    rsync -a --ignore-existing "$SRC/" "$DST/"
    rm -rf "$SRC"
    success "Merged $SRC → $DST"
else
    mv "$SRC" "$DST"
    success "Moved $SRC → $DST"
fi

# Fix ownership so root owns everything
chown -R root:root "$DST"
chmod -R u=rwX,go= "$DST"        # root-only access (keys are sensitive)
success "Ownership and permissions set on $DST"

# ── Install the signing script ────────────────────────────────────────────────
SIGN_SCRIPT_SRC="$(dirname "$(realpath "$0")")/efi-sign.sh"
SIGN_SCRIPT_DST="/usr/local/bin/efi-sign"

if [[ ! -f "$SIGN_SCRIPT_SRC" ]]; then
    die "Cannot find efi-sign.sh next to this script (expected: $SIGN_SCRIPT_SRC).\n       Place both scripts in the same directory and re-run."
fi

install -m 0755 "$SIGN_SCRIPT_SRC" "$SIGN_SCRIPT_DST"
success "Installed signing tool → $SIGN_SCRIPT_DST"

echo ""
echo -e "${GREEN}All done!${NC}"
echo -e "  UEFI keys : ${CYAN}${DST}${NC}"
echo -e "  Sign tool : ${CYAN}${SIGN_SCRIPT_DST}${NC}"
echo ""
echo -e "Usage example:"
echo -e "  sudo efi-sign /path/to/grubx64.efi"
