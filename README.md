# space-invaders-emulator

- Space Invaders is a 1978 shooter game made by Taito for arcade machines.
- It ran on the INTEL-8080.
- Currently, only disassmbler is finished with the cpu emulator being work in progress.

## Repo Tree

```
.
├── README.md
├── roms
│   ├── cpudiag.asm
│   ├── cpudiag.bin
│   ├── invaders
│   ├── invaders.e
│   ├── invaders.f
│   ├── invaders.g
│   └── invaders.h
└── src
    ├── cpu
    │   ├── cpu.c
    │   ├── cpu.h
    │   ├── decode.c
    │   └── instructions
    │       ├── arithmetic.c
    │       ├── data_transfer.c
    │       └── logic.c
    ├── disassembler
    │   └── disassembler.c
    └── main.c


```

## Resources Used

### General Help

- https://web.archive.org/web/20240914010101/http://www.emulator101.com/

### Auxiliary & Carry Flag

- https://retrocomputing.stackexchange.com/a/11268
- https://altairclone.com/downloads/manuals/8080%20Programmers%20Manual.pdf

### Instruction Set

- https://en.wikipedia.org/wiki/Intel_8080
- https://www.openbookproject.net/books/demystcomp/app_b.html

### Hardware & Memory Maps

- https://www.walkofmind.com/programming/side/hardware.htm
- https://computerarcheology.com/Arcade/SpaceInvaders/Hardware.html
- https://web.archive.org/web/20240914010101/http://www.emulator101.com/memory-maps.html
