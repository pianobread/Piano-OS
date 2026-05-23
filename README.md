# Piano-OS

### tools

```bash
sudo apt install make mingw-w64 sbsigntool qemu-system
```

### building

```bash
make -f make.mk all
```

### installing to efi partition from wsl

```bash
make -f make.mk install
```

### runing in qemu

- use vscode's run button and choose "run efi in qemu"

or

- use these commands
```bash
make -f make.mk disk

./scripts/qemu/start_qemu.sh -p disk
```