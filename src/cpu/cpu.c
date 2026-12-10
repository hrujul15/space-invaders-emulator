#include "cpu.h"
uint8_t memory[1 << 16];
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
// 110, Memory reference through HL, [PSEUDO REGISTER]
uint8_t M = 0;

// 11, Stack Pointer
uint16_t SP = 0;

// Program Counter
uint16_t PC = 0xFFFF;

/*
Flag registers and their bit positions in PSW:
7 	6 	5 	4 	3 	2 	1 	0
S 	Z 	- 	A 	- 	P 	- 	C
*/
// Flag Register
uint8_t FLAG = 0;

// Clocks
uint64_t CLOCK = 0;
