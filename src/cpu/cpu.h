#ifndef CPU_H
#define CPU_H
#include <stdint.h>

// RAM
extern uint8_t memory[(uint16_t)1 << (uint16_t)16];
// I/O address space
extern uint8_t IOspace[(uint16_t)1 << (uint16_t)8];
// Keep track of how many clock cycles have passed
extern uint64_t CLOCK;
// halt cpu if true
extern uint8_t HALT;

// Resources: https://www.openbookproject.net/books/demystcomp/app_b.html
//            https://en.wikipedia.org/wiki/Intel_8080
//            https://altairclone.com/downloads/manuals/8080%20Programmers%20Manual.pdf

// --- PINS ---
// interrupt enable, if disabled all interrupt requests rejected
extern uint8_t INTE;
// interupt request, interrupt routine is executed (if set to 1) at end
// of current instruction
extern uint8_t INT;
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
extern uint8_t A;
// 000, General Purpose
extern uint8_t B;
// 001, General Purpose
extern uint8_t C;
// 010, General Purpose
extern uint8_t D;
// 011, General Purpose
extern uint8_t E;
// 100, High Byte of HL Pair
extern uint8_t H;
// 101, Low Byte of HL Pair
extern uint8_t L;

// 11, Stack Pointer
extern uint16_t SP;

// Program Counter
extern uint16_t PC;

/*
Flag registers and their bit positions in PSW:
7 	6 	5 	4 	3 	2 	1 	0                            
S 	Z 	- 	A 	- 	P 	- 	C
*/
// Flag Register
extern uint8_t FLAG;

// helper
uint16_t _bit_set_to(uint16_t number, uint16_t n, uint8_t boolExp);
void _genericADDtoA(uint8_t num, uint8_t carry, uint8_t cycles);

// --- DECODE ---
void decode(uint8_t instruction);

// ------ INSTRUCTIONS ------

// --- STACK, I/O AND MACHINE CONTROL INSTRUCTIONS ---

// --- DATA TRANSFER INSTRUCTIONS ---
void NOP();
void LXI(uint8_t *lb, uint8_t *hb);
void STAX(uint8_t *lb, uint8_t *hb);
void MVI_Reg(uint8_t *reg);
void MVI_Mem();

// --- ARITHMATIC INSTRUCTIONS ---
void DAD(uint8_t *lb, uint8_t *hb);
void INX(uint8_t *lb, uint8_t *hb);
void DCX(uint8_t *lb, uint8_t *hb);
void INR_Reg(uint8_t *reg);
void INR_Mem();
void DCR_Reg(uint8_t *reg);
void DCR_Mem();
void ADD_Reg(uint8_t reg);
void ADD_Mem();
void SUB_Reg(uint8_t reg);
void SUB_Mem();
void ADC_Reg(uint8_t reg);
void ADC_Mem();
void SBB_Reg(uint8_t reg);
void SBB_Mem();
void ADI();
void ACI();
void SUI();
void SBI();
#endif
