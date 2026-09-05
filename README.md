# Piano-OS

### tools

```bash
sudo apt install mingw-w64 sbsigntool qemu-system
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
1- use vscode's run button

or

2- use these commands
```bash
make -f make.mk disk

./scripts/qemu/start_qemu.sh -p disk/
```

### reflection
i have enjoyed that whole process of building something myself and doing research etc and think that i have acheived what i originally set out to do which is trying new tools learing something new and discovering how things i use everyday work on a deeper level sure i got ambitious at some point and decided to actauly try doing these things i read about while researching like building a scheduler a memory manger and all of these fun things i honestly realized that i just enjoyed it at first because of the novelty and it was mostly just repetitive work that doesn't exactly allow me to experiment and discover as much as i had hoped for which is why i will be working on something else now a new big project that i think aligns more with my intrests and i enjoy much more (my ai project)

i might eventauly return though but if i were to do it again i would do it way diffrently this time around with a better scope
