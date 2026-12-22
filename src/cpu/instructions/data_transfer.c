#include "../cpu.h"

// --- DATA TRANSFER INSTRUCTIONS ---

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
