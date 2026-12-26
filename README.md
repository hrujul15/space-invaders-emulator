# i8080-emulator

- Emulator for the Intel 8080 CPU released back in 1974.
- All the 72 instructions are implemented in the `instructions` folder, grouped by category.

## Repo Tree

```
.
├── LICENSE
├── Makefile
├── README.md
└── src
    ├── cpu
    │   ├── cpu.c
    │   ├── cpu.h
    │   ├── execute.c
    │   ├── instructions
    │   │   ├── arithmetic.c
    │   │   ├── data_transfer.c
    │   │   ├── logic.c
    │   │   ├── machine_control.c
    │   │   └── program_flow.c
    │   └── test.c
    ├── disassembler
    │   ├── disassembler.c
    │   └── disassembler.h
    └── main.c
```

## Testing

- Download the `8080EXER.com`, `8080EXM.com`, `8080PRE.com`, `CPUTEST.com`, `TST8080.com` test roms from [here](https://altairclone.com/downloads/cpu_tests/).
- You can build the cpu by running `make`.
- Run:
  ```bash
  ./i8080_test tests/8080PRE.com
  ./i8080_test tests/TST8080.com
  ./i8080_test tests/CPUTEST.com
  ./i8080_test tests/8080EXM.com
  ./i8080_test tests/8080EXER.com
  ```
- **Note**: These ROMS do not test `IN`, `HLT`, `OUT`, `RST`, `EI`, `DI` for correctness.

## Expected Output:

```text
8080 Preliminary tests completeMICROCOSM ASSOCIATES 8080/8085 CPU DIAGNOSTIC
 VERSION 1.0  (C) 1980

 CPU IS OPERATIONAL
DIAGNOSTICS II V1.2 - CPU TEST
COPYRIGHT (C) 1981 - SUPERSOFT ASSOCIATES

ABCDEFGHIJKLMNOPQRSTUVWXYZ
CPU IS 8080/8085
BEGIN TIMING TEST
END TIMING TEST
CPU TESTS OK
8080 instruction exerciser
dad <b,d,h,sp>................  PASS! crc is:14474ba6
aluop nn......................  PASS! crc is:9e922f9e
aluop <b,c,d,e,h,l,m,a>.......  PASS! crc is:cf762c86
<daa,cma,stc,cmc>.............  PASS! crc is:bb3f030c
<inr,dcr> a...................  PASS! crc is:adb6460e
<inr,dcr> b...................  PASS! crc is:83ed1345
<inx,dcx> b...................  PASS! crc is:f79287cd
<inr,dcr> c...................  PASS! crc is:e5f6721b
<inr,dcr> d...................  PASS! crc is:15b5579a
<inx,dcx> d...................  PASS! crc is:7f4e2501
<inr,dcr> e...................  PASS! crc is:cf2ab396
<inr,dcr> h...................  PASS! crc is:12b2952c
<inx,dcx> h...................  PASS! crc is:9f2b23c0
<inr,dcr> l...................  PASS! crc is:ff57d356
<inr,dcr> m...................  PASS! crc is:92e963bd
<inx,dcx> sp..................  PASS! crc is:d5702fab
lhld nnnn.....................  PASS! crc is:a9c3d5cb
shld nnnn.....................  PASS! crc is:e8864f26
lxi <b,d,h,sp>,nnnn...........  PASS! crc is:fcf46e12
ldax <b,d>....................  PASS! crc is:2b821d5f
mvi <b,c,d,e,h,l,m,a>,nn......  PASS! crc is:eaa72044
mov <bcdehla>,<bcdehla>.......  PASS! crc is:10b58cee
sta nnnn / lda nnnn...........  PASS! crc is:ed57af72
<rlc,rrc,ral,rar>.............  PASS! crc is:e0d89235
stax <b,d>....................  PASS! crc is:2b0471e9
Tests complete8080 instruction exerciser
dad <b,d,h,sp>................  OK
aluop nn......................  OK
aluop <b,c,d,e,h,l,m,a>.......  OK
<daa,cma,stc,cmc>.............  OK
<inr,dcr> a...................  OK
<inr,dcr> b...................  OK
<inx,dcx> b...................  OK
<inr,dcr> c...................  OK
<inr,dcr> d...................  OK
<inx,dcx> d...................  OK
<inr,dcr> e...................  OK
<inr,dcr> h...................  OK
<inx,dcx> h...................  OK
<inr,dcr> l...................  OK
<inr,dcr> m...................  OK
<inx,dcx> sp..................  OK
lhld nnnn.....................  OK
shld nnnn.....................  OK
lxi <b,d,h,sp>,nnnn...........  OK
ldax <b,d>....................  OK
mvi <b,c,d,e,h,l,m,a>,nn......  OK
mov <bcdehla>,<bcdehla>.......  OK
sta nnnn / lda nnnn...........  OK
<rlc,rrc,ral,rar>.............  OK
stax <b,d>....................  OK
Tests complete
```

## Resources Used

- https://en.wikipedia.org/wiki/Intel_8080
- https://www.openbookproject.net/books/demystcomp/app_b.html
- https://altairclone.com/downloads/manuals/8080%20Programmers%20Manual.pdf

All C code was written by me and contains no AI generated code, excluding makefile.