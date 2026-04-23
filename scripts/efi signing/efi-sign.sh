#!/usr/bin/env bash

# =============================================================================
# efi-sign.sh  (installed to /usr/local/bin/efi-sign)
#
# Signs one or more EFI binaries with your custom DB key/cert and outputs
# a signed BOOTX64.efi (or BOOTX64(2).efi, BOOTX64(3).efi … on collision)
# in the current working directory.
#
# Usage:
#   sudo efi-sign <file.efi> [<file2.efi> ...]
#   sudo efi-sign --out-dir /some/dir <file.efi>
#   sudo efi-sign --replace <file.efi>
#   sudo efi-sign --help
#
# Requirements:  sbsign  (apt install sbsigntool)
# =============================================================================

set -uo pipefail

# ── Colour helpers ────────────────────────────────────────────────────────────
RED='\033[0;31m'; GREEN='\033[0;32m'; YELLOW='\033[1;33m'; CYAN='\033[0;36m'; NC='\033[0m'
info()    { echo -e "${CYAN}[INFO]${NC}  $*"; }
success() { echo -e "${GREEN}[OK]${NC}    $*"; }
warn()    { echo -e "${YELLOW}[WARN]${NC}  $*"; }
die()     { echo -e "${RED}[ERROR]${NC} $*" >&2; exit 1; }

# ── Defaults ──────────────────────────────────────────────────────────────────
KEYS_DIR="/root/UEFI_KEYS"
DB_KEY="${KEYS_DIR}/my_keys/keys/DB.key"
DB_CRT="${KEYS_DIR}/my_keys/public_keys/crt/DB.crt"
OUT_DIR="$(pwd)"          # default: current working directory
BASE_NAME="BOOTX64"
REPLACE=0               # when 1, overwrite existing output instead of versioning

# ── Usage ─────────────────────────────────────────────────────────────────────
usage() {
    cat <<EOF
Usage: $(basename "$0") [OPTIONS] <input.efi> [<input2.efi> ...]

Options:
  --out-dir DIR   Directory to write signed files into  (default: \$PWD)
  --keys-dir DIR  Root of the UEFI_KEYS tree            (default: /root/UEFI_KEYS)
  --db-key FILE   Override DB private key path
  --db-crt FILE   Override DB certificate path
  --name NAME     Base output name without extension     (default: BOOTX64)
  --replace       Overwrite existing output file instead of creating a versioned copy
  -h, --help      Show this help

Output naming (collision-safe):
  First file   → BOOTX64.efi
  Second file  → BOOTX64(2).efi
  Third file   → BOOTX64(3).efi  … and so on.
EOF
    exit 0
}

# ── Argument parsing ──────────────────────────────────────────────────────────
INPUTS=()
while [[ $# -gt 0 ]]; do
    case "$1" in
        --out-dir)  OUT_DIR="$2";  shift 2 ;;
        --keys-dir) KEYS_DIR="$2"; DB_KEY="${KEYS_DIR}/my_keys/keys/DB.key"
                                   DB_CRT="${KEYS_DIR}/my_keys/public_keys/crt/DB.crt"
                                   shift 2 ;;
        --db-key)   DB_KEY="$2";   shift 2 ;;
        --db-crt)   DB_CRT="$2";   shift 2 ;;
        --name)     BASE_NAME="$2"; shift 2 ;;
        --replace)  REPLACE=1;     shift ;;
        -h|--help)  usage ;;
        -*)         die "Unknown option: $1" ;;
        *)          INPUTS+=("$1"); shift ;;
    esac
done

[[ ${#INPUTS[@]} -gt 0 ]] || die "No input EFI file(s) specified. Use --help for usage."

# ── Sanity checks ─────────────────────────────────────────────────────────────
[[ $EUID -eq 0 ]] || die "sbsign needs access to the private key — run with sudo."

command -v sbsign  &>/dev/null || die "'sbsign' not found. Install it with:  apt install sbsigntool"
command -v sbverify &>/dev/null || warn "'sbverify' not found — post-sign verification will be skipped."

[[ -f "$DB_KEY" ]] || die "DB private key not found: $DB_KEY"
[[ -f "$DB_CRT" ]] || die "DB certificate not found: $DB_CRT"

mkdir -p "$OUT_DIR"

# ── Helper: next collision-safe output path ───────────────────────────────────
# Returns BOOTX64.efi, then BOOTX64(2).efi, BOOTX64(3).efi …
# With --replace always returns the base name (BOOTX64.efi).
next_output_path() {
    local base="$1" dir="$2"
    if [[ $REPLACE -eq 1 ]]; then
        echo "${dir}/${base}.efi"
        return
    fi
    local candidate="${dir}/${base}.efi"
    if [[ ! -e "$candidate" ]]; then
        echo "$candidate"
        return
    fi
    local n=2
    while [[ -e "${dir}/${base}(${n}).efi" ]]; do
        (( n++ ))
    done
    echo "${dir}/${base}(${n}).efi"
}

# ── Sign each input ───────────────────────────────────────────────────────────
SIGNED_COUNT=0
FAILED_COUNT=0

for INPUT in "${INPUTS[@]}"; do
    [[ -f "$INPUT" ]] || { warn "Skipping (not a file): $INPUT"; (( FAILED_COUNT++ )); continue; }

    OUT_PATH="$(next_output_path "$BASE_NAME" "$OUT_DIR")"
    OUT_FILE="$(basename "$OUT_PATH")"

    info "Signing : $(realpath "$INPUT")"
    info "Output  : $OUT_PATH"

    # Run sbsign and capture its exit code directly — no pipe, no pipefail interference.
    sbsign \
        --key  "$DB_KEY" \
        --cert "$DB_CRT" \
        --output "$OUT_PATH" \
        "$INPUT" 2>&1 | sed 's/^/         /'
    SBSIGN_RC=${PIPESTATUS[0]}

    if [[ $SBSIGN_RC -eq 0 ]]; then
        # Optional verification
        if command -v sbverify &>/dev/null; then
            if sbverify --cert "$DB_CRT" "$OUT_PATH" &>/dev/null; then
                success "Verified : $OUT_FILE ✓"
            else
                warn "Signature verification FAILED for $OUT_FILE — check your cert/key pair."
            fi
        fi

        success "Done     : $OUT_FILE"
        (( SIGNED_COUNT++ ))
    else
        warn "sbsign failed for $INPUT (exit $SBSIGN_RC) — removing partial output."
        rm -f "$OUT_PATH"
        (( FAILED_COUNT++ ))
    fi

    echo ""
done

# ── Summary ───────────────────────────────────────────────────────────────────
echo -e "${CYAN}─────────────────────────────────────────${NC}"
echo -e "  Signed  : ${GREEN}${SIGNED_COUNT}${NC} file(s)"
[[ $FAILED_COUNT -gt 0 ]] && echo -e "  Failed  : ${RED}${FAILED_COUNT}${NC} file(s)"
echo -e "  Out dir : ${CYAN}${OUT_DIR}${NC}"
echo -e "${CYAN}─────────────────────────────────────────${NC}"

[[ $FAILED_COUNT -eq 0 ]] || exit 1
