#include "../cpu.h"
#include <stdint.h>

// --- DATA TRANSFER INSTRUCTIONS ---

// Load with immediate value
void LXI(uint8_t *lb, uint8_t *hb) {
  *lb = memory[PC];
  *hb = memory[PC + 1];
  PC += 2;
  CLOCK += 10;
}

// Store A in memory address in register pair
void STAX(uint8_t *lb, uint8_t *hb) {
  uint16_t addr = ((uint16_t)(*hb) << (uint16_t)8) | (uint16_t)(*lb);
  memory[addr] = A;
  CLOCK += 7;
}

// Load with immediate value
void MVI_Reg(uint8_t *reg) {
  (*reg) = memory[PC];
  PC++;
  CLOCK += 7;
}

// Load with immediate value at memory byte from location given by HL pair
void MVI_Mem() {
  uint16_t addr = (((uint16_t)H << (uint16_t)8) | (uint16_t)L);
  memory[addr] = memory[PC];
  PC++;
  CLOCK += 10;
}

// Load A from memory address in register pair
void LDAX(uint8_t *lb, uint8_t *hb) {
  uint16_t addr = ((uint16_t)(*hb) << (uint16_t)8) | (uint16_t)(*lb);
  A = memory[addr];
  CLOCK += 7;
}

// Store HL at immediate address
void SHLD() {
  uint16_t addr = ((uint16_t)(memory[PC + 1]) << 8) | (uint16_t)(memory[PC]);
  PC += 2;
  memory[addr] = L;
  memory[addr + 1] = H;
  CLOCK += 16;
}

// Load HL from immediate address
void LHLD() {
  uint16_t addr = ((uint16_t)(memory[PC + 1]) << 8) | (uint16_t)(memory[PC]);
  PC += 2;
  L = memory[addr];
  H = memory[addr + 1];
  CLOCK += 16;
}

// Store A at immediate address
void STA() {
  uint16_t addr = ((uint16_t)(memory[PC + 1]) << 8) | (uint16_t)(memory[PC]);
  PC += 2;
  memory[addr] = A;
  CLOCK += 13;
}

// Load A from immediate address
void LDA() {
  uint16_t addr = ((uint16_t)(memory[PC + 1]) << 8) | (uint16_t)(memory[PC]);
  PC += 2;
  A = memory[addr];
  CLOCK += 13;
}

// Move value right to left
void MOV_Reg(uint8_t *left, uint8_t right) {
  (*left) = right;
  CLOCK += 5;
}

// Move value right to memory location
void MOV_Mem(uint8_t val) {
  uint16_t addr = (((uint16_t)H << (uint16_t)8) | (uint16_t)L);
  memory[addr] = val;
  CLOCK += 7;
}
