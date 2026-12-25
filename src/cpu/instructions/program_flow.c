#include "../cpu.h"

// Branch and program flow instructions

// Return from subroutines on condition
void _genericRETURNonCOND(uint8_t cond) {
  if (cond) {

    PC = ((memory[(uint16_t)(SP + 1)] << 8) | memory[SP]);
    SP += 2;
    CLOCK += 11;
  } else
    CLOCK += 5;
}

// Jump to address on condition
void _genericJUMPonCOND(uint8_t cond) {
  if (cond) {

    PC = ((memory[(uint16_t)(PC + 1)] << 8) | memory[PC]);
  } else {
    PC += 2;
  }
  CLOCK += 10;
}

// Call subroutine on condition
void _genericCALLonCOND(uint8_t cond) {
  if (cond) {

    PC += 2; // <- we want to store the pc of instruction after calling
             // instruction,

    memory[(uint16_t)(SP - 1)] = (PC >> 8);
    memory[(uint16_t)(SP - 2)] = (PC & 0xFF);
    SP -= 2;
    PC -= 2;
    PC = ((memory[PC + 1] << 8) | memory[PC]);
    CLOCK += 17;
  } else {
    PC += 2;
    CLOCK += 11;
  }
}

// Return if Non Zero
void RNZ() { _genericRETURNonCOND(!(FLAG & (1 << 6))); }

// Return if Zero
void RZ() { _genericRETURNonCOND((FLAG & (1 << 6))); }

// Return if Not Carry
void RNC() { _genericRETURNonCOND(!(FLAG & (1))); }

// Return if Carry
void RC() { _genericRETURNonCOND((FLAG & (1))); }

// Return if Parity Odd
void RPO() { _genericRETURNonCOND(!(FLAG & (1 << 2))); }

// Return if Parity Even
void RPE() { _genericRETURNonCOND((FLAG & (1 << 2))); }

// Return if Plus
void RP() { _genericRETURNonCOND(!(FLAG & (1 << 7))); }

// Return if Minus
void RM() { _genericRETURNonCOND((FLAG & (1 << 7))); }

// Jump to address
void RET() {
  _genericRETURNonCOND(0x1);
  CLOCK -= 1;
}

// Jump if Non Zero
void JNZ() { _genericJUMPonCOND(!(FLAG & (1 << 6))); }

// Jump if Zero
void JZ() { _genericJUMPonCOND((FLAG & (1 << 6))); }

// Jump if Not Carry
void JNC() { _genericJUMPonCOND(!(FLAG & (1))); }

// Jump if Carry
void JC() { _genericJUMPonCOND((FLAG & (1))); }

// Jump if Parity Odd
void JPO() { _genericJUMPonCOND(!(FLAG & (1 << 2))); }

// Jump if Parity Even
void JPE() { _genericJUMPonCOND((FLAG & (1 << 2))); }

// Jump if Plus
void JP() { _genericJUMPonCOND(!(FLAG & (1 << 7))); }

// Jump if Minus
void JM() { _genericJUMPonCOND((FLAG & (1 << 7))); }

// Jump to address
void JMP() { _genericJUMPonCOND(0x1); }

// Call if Not Zero
void CNZ() { _genericCALLonCOND(!(FLAG & (1 << 6))); }

// Call if Zero
void CZ() { _genericCALLonCOND((FLAG & (1 << 6))); }

// Call if Not Carry
void CNC() { _genericCALLonCOND(!(FLAG & (1))); }

// Call if Carry
void CC() { _genericCALLonCOND((FLAG & (1))); }

// Call if Parity Odd
void CPO() { _genericCALLonCOND(!(FLAG & (1 << 2))); }

// Call if Parity Even
void CPE() { _genericCALLonCOND((FLAG & (1 << 2))); }

// Call if Plus
void CP() { _genericCALLonCOND(!(FLAG & (1 << 7))); }

// Call if Minus
void CM() { _genericCALLonCOND((FLAG & (1 << 7))); }

// Call subroutine at address
void CALL() { _genericCALLonCOND(0x1); }

// Call restart subroutine
void RST(uint16_t addr) {
  memory[(uint16_t)(SP - 1)] = (PC >> 8);
  memory[(uint16_t)(SP - 2)] = (PC & 0xFF);
  SP -= 2;
  PC = addr;
  CLOCK += 11;
}

// Load program counter from HL
void PCHL() {
  uint16_t addr = ((H << 8) | L);
  PC = addr;
  CLOCK += 5;
}
