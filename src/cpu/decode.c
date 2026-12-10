#include "cpu.h"
#include <stdint.h>
#include <stdio.h>
void decode(uint8_t instruction) {
  uint8_t n1 = (instruction & 0xF);
  uint8_t n2 = (instruction >> 4);
  printf("DEBUG: n1: %x, n2: %x\n", n1, n2);
  PC++;
  switch (n1) {
  case 0x0:
    break;
  case 0x1:
    break;
  case 0x2:
    break;
  case 0x3:
    break;
  case 0x4:
    break;
  case 0x5:
    break;
  case 0x6:
    break;
  case 0x7:
    break;
  case 0x8:
    break;
  case 0x9:
    break;
  case 0xA:
    break;
  case 0xB:
    break;
  case 0xC:
    break;
  case 0xD:
    break;
  case 0xE:
    break;
  case 0xF:
    break;
  }
}

void i0x(uint8_t n2) {
  switch (n2) {
  case 0x0:
    NOP();
    break;
  case 0x1:
    LXI(&B, &C);
    break;
  }
}
