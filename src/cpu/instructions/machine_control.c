#include "../cpu.h"

// --- Stack, I/O and machine control instructions ---

// Do nothing!
void NOP() { CLOCK += 4; }

// Halt cpu, pause execution
void HLT() {
  HALT = 1;
  CLOCK += 7;
}

// Pop from stack into register pair
// PSW word: FLAG (lb), A (hb)
void POP(uint8_t *lb, uint8_t *hb) {
  *lb = memory[SP];
  *hb = memory[(uint16_t)(SP + 1)];
  SP += 2;
  CLOCK += 10;
}

// Push register pair to stack
// PSW word: FLAG (lb), A (hb)
void PUSH(uint8_t lb, uint8_t hb) {
  memory[(uint16_t)(SP - 2)] = lb;
  memory[(uint16_t)(SP - 1)] = hb;
  SP -= 2;
  CLOCK += 11;
}

// Output A to port
void OUT() {
  uint8_t portAddr = memory[PC];
  IOspace[portAddr] = A;
  PC++;
  CLOCK += 10;
}

// Input port to A
void IN() {
  uint8_t portAddr = memory[PC];
  A = IOspace[portAddr];
  PC++;
  CLOCK += 10;
}

// Exchange Top of stack (two bytes addressed by SP+1 and SP) with HL
void XTHL() {
  uint8_t temp = memory[SP];
  memory[SP] = L;
  L = temp;

  temp = memory[(uint16_t)(SP + 1)];
  memory[(uint16_t)(SP + 1)] = H;
  H = temp;
  CLOCK += 18;
}

// Disable Interrupts
void DI() {
  INTE = 0;
  CLOCK += 4;
}

// Enable Interrupts
void EI() {
  INTE = 1;
  CLOCK += 4;
}

// Load stack pointer from HL
void SPHL() {
  SP = ((H << 8) | L);
  CLOCK += 5;
}
