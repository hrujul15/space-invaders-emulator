#include "cpu.h"
#include <stdint.h>

// Do nothing!
void NOP() { CLOCK += 4; }

// Load with immediate value
void LXI(uint8_t *lb, uint8_t *hb) {
  *lb = memory[PC];
  *hb = memory[PC + 1];
  PC += 2;
  CLOCK += 10;
}

// Store A in memory address in register pair
void STAX(uint8_t *lb, uint8_t *hb) {
  uint16_t addr = ((*hb) << 4) | (*lb);
  memory[addr] = A;
  CLOCK += 7;
}

// Increment register pair
void INX(uint8_t *lb, uint8_t *hb) {
  uint16_t rp = ((*hb) << 4) | (*lb);
  rp++;
  *lb = (rp & 0xFF);
  *hb = (rp >> 4);
  CLOCK += 5;
}

// Increment Register or Memory
// void INR(uint8_t *reg) { (*reg) += 1; }
