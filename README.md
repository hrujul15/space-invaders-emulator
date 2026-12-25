# space-invaders-emulator

- Space Invaders is a 1978 shooter game made by Taito for arcade machines.
- Currently disassembler and the cpu emulator are done, cpu emulator passes all standard tests.

## Testing

- See [TESTING.md](tests/TESTING.md)

## Repo Tree

```
.
├── LICENSE
├── Makefile
├── README.md
├── src
│   ├── cpu
│   │   ├── cpu.c
│   │   ├── cpu.h
│   │   ├── execute.c
│   │   ├── instructions
│   │   │   ├── arithmetic.c
│   │   │   ├── data_transfer.c
│   │   │   ├── logic.c
│   │   │   ├── machine_control.c
│   │   │   └── program_flow.c
│   │   └── test.c
│   ├── disassembler
│   │   ├── disassembler.c
│   │   └── disassembler.h
│   └── main.c
└── tests
    └── TESTING.md

```

## Resources Used

- https://web.archive.org/web/20240914010101/http://www.emulator101.com/
- https://en.wikipedia.org/wiki/Intel_8080
- https://www.openbookproject.net/books/demystcomp/app_b.html
- https://altairclone.com/downloads/manuals/8080%20Programmers%20Manual.pdf
- https://www.walkofmind.com/programming/side/hardware.htm
- https://computerarcheology.com/Arcade/SpaceInvaders/Hardware.html
