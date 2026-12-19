#include "../utils.h"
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
  uint16_t addr = ((*hb) << 8) | (*lb);
  memory[addr] = A;
  CLOCK += 7;
}

// Increment register pair
void INX(uint8_t *lb, uint8_t *hb) {
  uint16_t rp = ((*hb) << 8) | (*lb);
  rp++;
  *lb = (rp & 0xFF);
  *hb = (rp >> 8);
  CLOCK += 5;
}

// Increment Register
void INR_Reg(uint8_t *reg) {
  setSZAPFlags(*reg, 1, (*reg) + 1);
  (*reg) += 1;
  CLOCK += 5;
}

// Increment Memory byte at location given by HL pair
void INR_Mem() {
  uint16_t addr = ((H << 8) | L);
  setSZAPFlags(memory[addr], 1, (memory[addr]) + 1);
  memory[addr]++;
  CLOCK += 10;
}

// Decrement Register
void DCR_Reg(uint8_t *reg) {
  int x = 0xf;
  setSZAPFlags(*reg, 1, (*reg) - 1);
  (*reg) -= 1;
  CLOCK += 5;
}

// Decrement Memory byte at location given by HL pair
void DCR_Mem() {
  uint16_t addr = ((H << 8) | L);
  setSZAPFlags(memory[addr], 1, (memory[addr]) - 1);
  memory[addr]--;
  CLOCK += 10;
}

// Load with immediate value
void MVI_Reg(uint8_t *reg) {
  (*reg) = memory[PC];
  PC++;
  CLOCK += 7;
}

// Load with immediate value at memory byte from location given by HL pair
void MVI_Mem() {
  uint16_t addr = ((H << 8) | L);
  memory[addr] = memory[PC];
  PC++;
  CLOCK += 10;
}

// Double Add; register pair is added to HL
void DAD(uint8_t *lb, uint8_t *hb) {
  uint16_t rp = ((*hb) << 8) | (*lb);
  uint16_t hl = ((H) << 8) | (L);
  hl += rp;
  L = (hl & 0xFF);
  H = (hl >> 8);
  CLOCK += 10;
}
