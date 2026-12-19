#include "utils.h"
#include "cpu/cpu.h"
#include <stdint.h>

// Set Sign, Zero, Auxiliary Carry, Parity Flags
void setSZAPFlags(uint8_t operand1, uint8_t operand2, uint16_t result) {

  // Zero Flag
  FLAG |= ((result == 0) << 6);

  // Sign Flag
  FLAG |= (result >> 7);

  // Auxilary FLag
  // FUCK AUXILIARY CARRY, GIVING UP PROJECT CUZ OF THAT

  // Parity flag
  uint8_t evenBits = 0;
  for (int i = 0; i < 16; i++) {
    evenBits += ((result >> i) & 0x1);
  }
  FLAG |= (!(evenBits & 0x1) << 2);
}

// Carry Flag
void setCarryFlag(uint8_t operand1, uint8_t operand2, uint16_t result) {
  uint8_t res = ((operand1 >> 7) && (operand2 >> 7)) ||
                (((operand1 >> 7) || (operand2 >> 7)) && !(result >> 7));
  FLAG |= res;
}
