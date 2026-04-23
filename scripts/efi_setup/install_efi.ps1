# install_efi.ps1 — Stage 2 (runs elevated in PowerShell)
# Called automatically by install_efi.sh via Start-Process -Verb RunAs.
#
# Finds the existing firmware entry matching -BootName, updates its path
# to point at the new binary, and copies the binary to the ESP.
# If no entry matches the name, asks the user to pick from the current list.

param(
    [Parameter(Mandatory=$true)]  [string]$BinaryPath,
    [Parameter(Mandatory=$true)]  [string]$EfiDest,
    [Parameter(Mandatory=$true)]  [string]$BootName
)

Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

function Write-Step { param([string]$msg) Write-Host "`n[*] $msg" -ForegroundColor Cyan }
function Write-OK   { param([string]$msg) Write-Host "    OK  $msg" -ForegroundColor Green }
function Write-Fail {
    param([string]$msg)
    Write-Host "`n    ERR $msg" -ForegroundColor Red
    Read-Host "`nPress Enter to close"
    exit 1
}

Write-Host "`n=== EFI Installer — Stage 2 (elevated) ===" -ForegroundColor Yellow
Write-Host "  Source   : $BinaryPath"
Write-Host "  EFI dest : $EfiDest"
Write-Host "  Label    : $BootName"

# -- 1. Verify source binary ---------------------------------------------------
Write-Step "Verifying source binary"
if (-not (Test-Path $BinaryPath)) { Write-Fail "Binary not found: $BinaryPath" }
Write-OK $BinaryPath

# -- 2. Find the firmware entry to edit ---------------------------------------
# Parse bcdedit /enum firmware into a list of {guid, description} objects.
Write-Step "Locating firmware entry: '$BootName'"

$enumOut  = bcdedit /enum firmware 2>&1 | Out-String
$entries  = @()
$blocks   = $enumOut -split '(?=identifier\s+\{)'

foreach ($block in $blocks) {
    if ($block -match 'identifier\s+(\{[0-9a-fA-F\-]+\})' ) {
        $g = $matches[1]
        $d = if ($block -match 'description\s+(.+)') { $matches[1].Trim() } else { '(no description)' }
        $entries += [PSCustomObject]@{ Guid = $g; Desc = $d }
    }
}

$target = $entries | Where-Object { $_.Desc -eq $BootName } | Select-Object -First 1

if (-not $target) {
    Write-Host "`n    No firmware entry found with description '$BootName'." -ForegroundColor Yellow
    Write-Host "    Current firmware entries:"
    $i = 0
    foreach ($e in $entries) {
        Write-Host "      [$i] $($e.Desc)  —  $($e.Guid)"
        $i++
    }
    $choice = Read-Host "`n    Enter the number of the entry to edit"
    if ($choice -notmatch '^\d+$' -or [int]$choice -ge $entries.Count) {
        Write-Fail "Invalid selection."
    }
    $target = $entries[[int]$choice]
    Write-Host "    Selected: $($target.Desc)  ($($target.Guid))" -ForegroundColor Cyan
}

Write-OK "Entry to edit: '$($target.Desc)'  GUID: $($target.Guid)"

# -- 3. Mount ESP via diskpart -------------------------------------------------
Write-Step "Mounting ESP"

$usedLetters = (Get-PSDrive -PSProvider FileSystem).Name
$freeLetter  = 'ZYXWVUTS'.ToCharArray() |
               Where-Object { $usedLetters -notcontains $_.ToString() } |
               Select-Object -First 1
if ($null -eq $freeLetter) { Write-Fail "No free drive letter available." }

$dpList = "select disk 0`nlist partition"
$dpOut  = $dpList | diskpart
$sysLine = $dpOut | Where-Object { $_ -match '\bSystem\b' } | Select-Object -First 1
if (-not $sysLine) { Write-Fail "No System partition found on Disk 0." }
if ($sysLine -notmatch 'Partition\s+(\d+)') { Write-Fail "Could not parse partition number from: $sysLine" }
$espPart = $matches[1]

"select disk 0`nselect partition $espPart`nassign letter=$freeLetter noerr" | diskpart | Out-Null

if (-not (Test-Path "${freeLetter}:\")) {
    Write-Fail "ESP did not appear at ${freeLetter}:\ after diskpart assign."
}
Write-OK "ESP (Partition $espPart) mounted at ${freeLetter}:\"

# -- 4. Copy EFI binary --------------------------------------------------------
Write-Step "Copying EFI binary"

$EfiDest  = $EfiDest.TrimStart('\')
$fullDest = Join-Path "${freeLetter}:\" $EfiDest
$destDir  = Split-Path $fullDest -Parent

if (-not (Test-Path $destDir)) {
    New-Item -ItemType Directory -Path $destDir -Force | Out-Null
    Write-OK "Created directory: $destDir"
}

Copy-Item -Path $BinaryPath -Destination $fullDest -Force
Write-OK "Copied to: $fullDest"

# -- 5. Update the entry's path ------------------------------------------------
Write-Step "Updating firmware entry path"

$bcdeditPath = '\' + $EfiDest
bcdedit /set $target.Guid path $bcdeditPath | Out-Null
Write-OK "Path set to: $bcdeditPath"

# -- 6. Remove temporary drive letter -----------------------------------------
Write-Step "Removing temporary drive letter"
"select disk 0`nselect partition $espPart`nremove letter=$freeLetter noerr" | diskpart | Out-Null
Write-OK "Done"

# -- 7. Suspend BitLocker for one reboot ---------------------------------------
Write-Step "Suspending BitLocker for one reboot"
try {
    Suspend-BitLocker -MountPoint C: -RebootCount 1 | Out-Null
    Write-OK "BitLocker will reseal on next boot — no recovery key prompt"
} catch {
    Write-Host "    WARN: BitLocker suspend failed (may not be active): $_" -ForegroundColor Yellow
}

# -- 8. Summary ----------------------------------------------------------------
Write-Host ""
Write-Host "=== Done! ===" -ForegroundColor Green
Write-Host "  Entry : $($target.Desc)  ($($target.Guid))"
Write-Host "  Path  : $bcdeditPath"
Write-Host ""
Write-Host "Reboot and press F12 to select it."
Write-Host ""
Read-Host "Press Enter to close"
