# Piano-OS 
(was at some point the goal but i am satisfied with where we got even though not a real os yet)

### reflection
i have enjoyed that whole process of building something myself and doing research etc and think that i have acheived what i originally set out to do which is trying new tools learing something new and discovering how things i use everyday work on a deeper level sure i got ambitious at some point and decided to actauly try doing these things i read about while researching like building a scheduler a memory manger and all of these os from scratch fun things but i honestly realized that i just enjoyed it at first because of the novelty but i kind of made it repetitive the scope i decided orginaly that doesn't exactly allow me to experiment and discover as much as i had hoped for which is why i will be working on something else now a new big project that i think aligns more with my intrests and i enjoy much more (my ai project)

i might eventauly return though but if i were to do it again i would do it way diffrently this time around with a better scope
(for refrence back then i was planning on how i could make it totaly diffrent from from posix and windows ideas completely something drasticaly diffrent which is why i said bad scope as i was kind of too restrictive and each design i would think of i would turn down because i didn't want it sharing anything in common with either)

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

note:
all of this code was written by me except the couple helping signing scripts etc in the scripts folder
(back when i used to run it on directly on my laptop and it had to be signed etc and it need signing with my db key to get past secure boot as well as getting it tp the usb and all that tediuos work which at some point i had to stop and resort to putting it on the efi partition since i lost the usb stick and that was the only way besides qemu which i didn't figure out yet)


biggest memories 

first gop frambuffer actaul drawing 
<img width="1920" height="1080" alt="1" src="https://github.com/user-attachments/assets/4c7cb7ed-f192-44cb-812f-9bd93a257e26" />

the time i went bad (casting issue and an infite loop)
we got stuck in there for a while and eventauly discovered ctrl alt del could restart the device even if it is stuck 
<img width="1920" height="1080" alt="2" src="https://github.com/user-attachments/assets/0269cad3-4e76-435b-888f-8dfd5057af23" />

console input though the input protocol plus the mess i kind of made to get the way i wanted
<img width="1920" height="1080" alt="3" src="https://github.com/user-attachments/assets/bb5e5e1d-9d1f-486a-8b50-7064640a98a3" />
