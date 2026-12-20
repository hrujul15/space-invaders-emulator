#include "cpu.h"
#include <stdint.h>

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

// --- ARITHMATIC INSTRUCTIONS ---

/*
arithmatic
[] inx: rp = rp + 1; ; 5
[] inr: r/m = r/m + 1; szap; 5/10
[] dcr: r/m = r/m - 1; szap; 5/10
[] dad: hl = hl + rp; c; 10 -> MAKE SEPARATE
[] dcx: rp = rp - 1; ;5
[] add; a = a + r/m; szpac; 4/7
[] adc; a = a + r/m + c; szapc; 4/7
[] sub; a = a - r/m; szapc; 4/7
[] sbb; a = a - r/m - c; szapc; 4/7
[] adi; a = a + imm; szapc; 7
[] aci; a = a + imm + c; szapc; 7
[] sui; a = a - imm; szapc; 7
[] sbi; a = a - imm - c; szapc; 7
 */
// standard 2's complement representation: -x == ~x + 1
// source: https://retrocomputing.stackexchange.com/a/11268
// carry generated at n-1th bit out: ((a ^ b ^ res)&(1<<n))

// -- helper functions --

// set a bit to 0 or 1,
// Source - https://stackoverflow.com/a/47990
inline uint16_t _bit_set_to(uint16_t number, uint16_t n, uint8_t boolExp) {
  return (number & ~((uint16_t)1 << n)) | ((uint16_t)boolExp << n);
}

// Increment or decrement register pair
// used for INX and DCX
void _idrp(uint8_t *lb, uint8_t *hb, int sign) {
  uint16_t rp = ((*hb) << 8) | (*lb);
  rp += sign;
  *lb = (rp & 0xFF);
  *hb = (rp >> 8);
  CLOCK += 5;
}

// Increment or decrement individual register or memory;
// give register or memory location as input
// used for INR and DCR
void _idr(uint8_t *valAddr, uint8_t addend, uint8_t cycles) {
  uint16_t result = (uint16_t)(*valAddr) + addend;
  (*valAddr) = 0xFF & result;
  // Zero Flag
  FLAG = _bit_set_to(FLAG, 6, (result == 0));

  // Sign Flag
  FLAG = _bit_set_to(FLAG, 7, (result >> 7));

  // Auxilary FLag
  uint8_t auxFlag = (((result ^ (*valAddr) ^ addend) & (1 << 4)) > 0);
  FLAG = _bit_set_to(FLAG, 4, auxFlag);

  // Parity flag
  uint8_t evenBits = 0;
  for (int i = 0; i < 16; i++) {
    evenBits += ((result >> i) & 0x1);
  }
  FLAG = _bit_set_to(FLAG, 2, !(evenBits & 0x1));

  CLOCK += cycles;
}

// Generic add function to add to Accumulator register
// used for implementation of majority of arithmatic instructions
void _genericADDtoA(uint8_t num, uint8_t carry, uint8_t cycles) {
  uint16_t addend = (uint16_t)carry + num;
  uint16_t result = (uint16_t)A + addend;
  A = 0xFF & result;
  // Zero Flag
  FLAG = _bit_set_to(FLAG, 6, (result == 0));

  // Sign Flag
  FLAG = _bit_set_to(FLAG, 7, (result >> 7));

  // Auxilary FLag
  uint8_t auxFlag = (((addend ^ result ^ A) & (1 << 4)) > 0);
  FLAG = _bit_set_to(FLAG, 4, auxFlag);

  // Parity flag
  uint8_t evenBits = 0;
  for (int i = 0; i < 16; i++) {
    evenBits += ((result >> i) & 0x1);
  }
  FLAG = _bit_set_to(FLAG, 2, !(evenBits & 0x1));

  // Carry Flag
  uint8_t carryFlag = (((addend ^ result ^ A) & (1 << 8)) > 0);
  FLAG = _bit_set_to(FLAG, 0, carryFlag);
  CLOCK += cycles;
}

// -- ~ --

// Double Add; register pair is added to HL
void DAD(uint8_t *lb, uint8_t *hb) {
  uint32_t rp = ((*hb) << 8) | (*lb);
  uint32_t hl = ((H) << 8) | (L);
  uint32_t res = rp + hl;

  // carry out of 15th bit
  FLAG = FLAG & 0 | (res > 0xffff);

  hl = (0xFFFF & res);
  L = (hl & 0xFF);
  H = (hl >> 8);
  CLOCK += 10;
}

// Increment Register Pair
void INX(uint8_t *lb, uint8_t *hb) { _idrp(lb, hb, +1); }

// Decrement Register Pair
void DCX(uint8_t *lb, uint8_t *hb) { _idrp(lb, hb, -1); }

// Increment Register
void INR_Reg(uint8_t *reg) { _idr(reg, (uint8_t)1, 5); }

// Increment Memory byte at location given by HL pair
void INR_Mem() {
  uint16_t addr = ((H << 8) | L);
  _idr(&memory[addr], (uint8_t)1, 10);
}

// Decrement Register
void DCR_Reg(uint8_t *reg) { _idr(reg, ~((uint8_t)1) + (uint8_t)1, 5); }

// Decrement Memory byte at location given by HL pair
void DCR_Mem() {
  uint16_t addr = ((H << 8) | L);
  _idr(&memory[addr], ~((uint8_t)1) + (uint8_t)1, 10);
}

// Add Register or Memory to Accumulator
void ADD_Reg(uint8_t reg) { _genericADDtoA(reg, 0, 4); }
void ADD_Mem() {
  uint16_t addr = ((H << 8) | L);
  _genericADDtoA(memory[addr], 0, 7);
}

// Subtract Register or Memory to Accumulator
void SUB_Reg(uint8_t reg) {
  uint8_t val = ~((uint8_t)reg) + (uint8_t)1;
  _genericADDtoA(val, 0, 4);
  // flipping carry bit
  FLAG ^= 0x1;
}
void SUB_Mem() {
  uint16_t addr = ((H << 8) | L);
  uint8_t val = ~((uint8_t)memory[addr]) + (uint8_t)1;
  _genericADDtoA(val, 0, 7);
  // flipping carry bit
  FLAG ^= 0x1;
}

// Add Register or Memory to Accumulator with Carry
void ADC_Reg(uint8_t reg) { _genericADDtoA(reg, (FLAG & 0x1), 4); }
void ADC_Mem() {
  uint16_t addr = ((H << 8) | L);
  _genericADDtoA(memory[addr], (FLAG & 0x1), 7);
}

// Subtract Register or Memory to Accumulator with Borrow
void SBB_Reg(uint8_t reg) {
  uint8_t val = ~((uint8_t)reg);
  _genericADDtoA(val, !(FLAG & 0x1), 4);
  // flipping carry bit
  FLAG ^= 0x1;
}
void SBB_Mem() {
  uint16_t addr = ((H << 8) | L);
  uint8_t val = ~((uint8_t)memory[addr]);
  _genericADDtoA(val, !(FLAG & 0x1), 7);
  // flipping carry bit
  FLAG ^= 0x1;
}

// Add immediate value to A, (memory[PC+1])
void ADI() {
  _genericADDtoA(memory[PC + 1], 0, 7);
  PC++;
}

// Add immediate value to A with carry, (memory[PC+1])
void ACI() {
  _genericADDtoA(memory[PC + 1], (FLAG & 0x1), 7);
  PC++;
}

// Subtract immediate value from A, (memory[PC+1])
void SUI() {
  uint8_t val = ~((uint8_t)memory[PC + 1]) + (uint8_t)1;
  _genericADDtoA(val, 0, 7);
  PC++;
  FLAG ^= 0x1;
}

// Add immediate value from A with borrow, (memory[PC+1])
void SBI() {
  uint8_t val = ~((uint8_t)memory[PC + 1]);
  _genericADDtoA(val, !(FLAG & 0x1), 7);
  PC++;
  FLAG ^= 0x1;
}

// --- LOGICAL INSTRUCTIONS ---
