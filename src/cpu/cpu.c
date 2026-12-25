#include "cpu.h"

uint8_t memory[(uint16_t)1 << (uint16_t)16];
uint8_t IOspace[(uint16_t)1 << (uint16_t)8];
// Clocks
uint64_t CLOCK = 0;

uint8_t HALT = 0;

// interrupt enable
uint8_t INTE = 0;
// interupt request
uint8_t INT = 0;

// --- REGISTERS ---

/*
Register Pair Encoding
Code Pair
00 BC
01 DE
10 HL
11 SP
*/

// Code: 111, Accumulator
uint8_t A = 0;
// 000, General Purpose
uint8_t B = 0;
// 001, General Purpose
uint8_t C = 0;
// 010, General Purpose
uint8_t D = 0;
// 011, General Purpose
uint8_t E = 0;
// 100, High Byte of HL Pair
uint8_t H = 0;
// 101, Low Byte of HL Pair
uint8_t L = 0;

// 11, Stack Pointer
uint16_t SP = 0xFFFF;

// Program Counter
uint16_t PC = 0;

/*
Flag registers and their bit positions in PSW:
7 	6 	5 	4 	3 	2 	1 	0                                   
S 	Z 	0 	A 	0 	P 	1 	C
*/
uint8_t FLAG = (1 << 1);

