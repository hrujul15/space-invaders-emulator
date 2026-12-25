#include "../cpu.h"


// --- LOGICAL INSTRUCTIONS ---
/*
    //
https://bitsavers.org/components/intel/MCS80/9800301D_8080_8085_Assembly_Language_Programming_Manual_May81.pdf
    // " The 8080 logical AND instructions set the flag to reflect the logical
OR of bit 3 of the values involved in the AND operation."
accumulator[A] bits: [7 6 5 4 3 2 1 0]
[] rlc: c=A7; a << 1, A0=c[we putting old A7 before shift into A0]; c; 4
[] rrc: c=A0; a >> 1, A7=c; c; 4
[] ral: store carry bit in oldC; c=A7; a << 1; A0=oldC; c; 4
[] rar: store carry bit in oldC; c=A0; a >> 1; A7=oldC; c; 4
[] daa: lb > 9 or ac = 1 then A = A + 0x6; hb > 9 or c == 1 then A = A + 0x60;
szapc; 4
[] cma: A = ~A; ; 4
[] stc: c = 1; c; 4
[] cmc: c = ~c; c; 4
[] ana: A = A & r/m; szapc, c = 0; 4/7
[] xra: A = A ^ r/m; szapc, a = 0, c = 0; 4/7
[] ora: A = A | r/m; szapc, a = 0, c = 0; 4/7
[] cmp: temp = A - r/m; szapc, flags set according to standard subtraction; 4/7
[] -> following instructions are 2 bytes long
[] ani: A = A & imm; szapc, c = 0; 7
[] xri: A = A ^ imm; szapc, a = 0, c = 0; 7
[] ori: A = A | imm; szpac, a = 0, c = 0; 7
[] cpi: temp = A - imm; szapc, flags set according to standard subtraction; 7
*/

// Rotate A Left (Circular)
void RLC() {
  FLAG = _bit_set_to(FLAG, 0, (A >> 7));
  A <<= 1;
  A = _bit_set_to(A, 0, (FLAG & 0x1));
  CLOCK += 4;
}

// Rotate A Right (Circular)
void RRC() {
  FLAG = _bit_set_to(FLAG, 0, (A & 0x1));
  A >>= 1;
  A = _bit_set_to(A, 7, (FLAG & 0x1));
  CLOCK += 4;
}

// Rotate A Left through carry
void RAL() {
  uint8_t oldC = (FLAG & 0x1);
  FLAG = _bit_set_to(FLAG, 0, (A >> 7));
  A <<= 1;
  A = _bit_set_to(A, 0, (oldC));
  CLOCK += 4;
}

// Rotate A Right through carry
void RAR() {
  uint8_t oldC = (FLAG & 0x1);
  FLAG = _bit_set_to(FLAG, 0, (A & 0x1));
  A >>= 1;
  A = _bit_set_to(A, 7, (oldC));
  CLOCK += 4;
}

// Decimal Adjust Accumulator
void DAA() {
  // Preserving carry flag so it doesnt get reset when we add 0x6;
  uint8_t cy = (FLAG & 0x1);

  if ((A & 0xF) > 9 || (FLAG & (0x1 << 4))) {
    _genericADDtoA(0x6, 0, 0);
  }

  // if lower nibble addition resulted in carry
  cy |= (FLAG & 0x1);

  if ((A >> 4) > 9 || cy) {
    // Preserving aux. carry flag so it doesnt get reset when we add 0x60;
    uint8_t aux = (FLAG & (1 << 4)) > 0;

    _genericADDtoA(0x60, 0, 0);

    // if higher nibble addition resulted in carry
    cy |= (FLAG & 0x1);
    FLAG = _bit_set_to(FLAG, 4, aux);
  }

  // here to update ZSP flag if above additions dont occur
  _updateZSPflag(A);
  FLAG = _bit_set_to(FLAG, 0, cy);
  CLOCK += 4;
}

// Complement A
void CMA() {
  A = (uint8_t)~A;
  CLOCK += 4;
}

// Set Carry Flag
void STC() {
  FLAG = _bit_set_to(FLAG, 0, (0x1));
  CLOCK += 4;
}

// Complement Carry Flag
void CMC() {
  FLAG = _bit_set_to(FLAG, 0, !(FLAG & 0x1));
  CLOCK += 4;
}

// updates Zero, Sign, Parity flag depending on result
void _updateZSPflag(uint8_t result) {
  // Zero Flag
  FLAG = _bit_set_to(FLAG, 6, (result == 0));

  // Sign Flag
  FLAG = _bit_set_to(FLAG, 7, (result >> 7));

  // Parity flag
  uint8_t evenBits = stdc_count_ones(result);
  FLAG = _bit_set_to(FLAG, 2, !(evenBits & 0x1));
}

// AND A with register or memory location
void ANA_Reg(uint8_t reg) {
  uint8_t auxflag = (((A | reg) & (1 << 3)));
  A &= reg;
  _updateZSPflag(A);
  FLAG = _bit_set_to(FLAG, 0, 0);
  FLAG = _bit_set_to(FLAG, 4, auxflag);

  CLOCK += 4;
}
void ANA_Mem() {
  uint16_t addr = ((H << 8) | L);
  uint8_t auxflag = (((A | memory[addr]) & (1 << 3)));
  A &= memory[addr];
  _updateZSPflag(A);
  FLAG = _bit_set_to(FLAG, 0, 0);
  FLAG = _bit_set_to(FLAG, 4, auxflag);
  CLOCK += 7;
}

// XOR A with register or memory location
void XRA_Reg(uint8_t reg) {
  A ^= reg;
  _updateZSPflag(A);
  FLAG = _bit_set_to(FLAG, 0, 0);
  FLAG = _bit_set_to(FLAG, 4, 0);
  CLOCK += 4;
}
void XRA_Mem() {
  uint16_t addr = ((H << 8) | L);
  A ^= memory[addr];
  _updateZSPflag(A);
  FLAG = _bit_set_to(FLAG, 0, 0);
  FLAG = _bit_set_to(FLAG, 4, 0);
  CLOCK += 7;
}

// OR A with register or memory location
void ORA_Reg(uint8_t reg) {
  A |= reg;
  _updateZSPflag(A);
  FLAG = _bit_set_to(FLAG, 0, 0);
  FLAG = _bit_set_to(FLAG, 4, 0);
  CLOCK += 4;
}
void ORA_Mem() {
  uint16_t addr = ((H << 8) | L);
  A |= memory[addr];
  _updateZSPflag(A);
  FLAG = _bit_set_to(FLAG, 0, 0);
  FLAG = _bit_set_to(FLAG, 4, 0);
  CLOCK += 7;
}

// Compare A with register or memory value
void CMP_Reg(uint8_t reg) {
  uint8_t temp = A;
  uint8_t val = (uint8_t)~(reg);
  _genericADDtoA(val, 1, 4);
  // flipping carry bit
  FLAG ^= 0x1;
  A = temp;
}
void CMP_Mem() {
  uint8_t temp = A;
  uint16_t addr = ((H << 8) | L);
  uint8_t val = (uint8_t)~(memory[addr]);
  _genericADDtoA(val, 1, 7);
  // flipping carry bit
  FLAG ^= 0x1;
  A = temp;
}

// AND A with immediate value
void ANI() {
  uint8_t auxflag = (((A | memory[PC]) & (1 << 3)));
  A &= memory[PC];
  _updateZSPflag(A);
  FLAG = _bit_set_to(FLAG, 0, 0);
  FLAG = _bit_set_to(FLAG, 4, auxflag);
  PC++;
  CLOCK += 7;
}

// XOR A with immediate value
void XRI() {
  A ^= memory[PC];
  _updateZSPflag(A);
  FLAG = _bit_set_to(FLAG, 0, 0);
  FLAG = _bit_set_to(FLAG, 4, 0);
  PC++;
  CLOCK += 7;
}

// OR A with immediate value
void ORI() {
  A |= memory[PC];
  _updateZSPflag(A);
  FLAG = _bit_set_to(FLAG, 0, 0);
  FLAG = _bit_set_to(FLAG, 4, 0);
  PC++;
  CLOCK += 7;
}
// Compare A with immediate value
void CPI() {
  uint8_t temp = A;
  uint16_t val = ((uint8_t)~(memory[PC]));
  _genericADDtoA(val, 1, 7);
  // flipping carry bit
  FLAG ^= 0x1;
  A = temp;
  PC++;
}
