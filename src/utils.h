#include <stdint.h>
#define UTILS_H
#ifdef UTILS_H

typedef struct {
  uint8_t lb;
  uint8_t hb;
} pair;

void setSZAPFlags(uint8_t operand1, uint8_t operand2, uint16_t result);
void setCarryFlag(uint8_t operand1, uint8_t operand2, uint16_t result);

#endif
