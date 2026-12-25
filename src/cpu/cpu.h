#ifndef CPU_H
#define CPU_H
#include <stdint.h>
#include "stdbit.h"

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

// --- DECODE ---
int execute(uint8_t instruction);

// ------ INSTRUCTIONS ------

// --- ARITHMATIC INSTRUCTIONS ---
void _idrp(uint8_t *lb, uint8_t *hb, int sign);
void _idr(uint8_t *valAddr, uint8_t addend, uint8_t carry, uint8_t cycles);
void _genericADDtoA(uint8_t num, uint8_t carry, uint8_t cycles);
void DAD(uint8_t *lb, uint8_t *hb);
void DAD_SP();
void INX(uint8_t *lb, uint8_t *hb);
void INX_SP();
void DCX(uint8_t *lb, uint8_t *hb);
void DCX_SP();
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

// --- DATA TRANSFER INSTRUCTIONS ---
void LXI(uint8_t *lb, uint8_t *hb);
void LXI_SP();
void STAX(uint8_t *lb, uint8_t *hb);
void MVI_Reg(uint8_t *reg);
void MVI_Mem();
void LDAX(uint8_t *lb, uint8_t *hb);
void SHLD();
void LHLD();
void STA();
void LDA();
void MOV_Reg(uint8_t *left, uint8_t right);
void MOV_Mem(uint8_t val);
void XCHG();

// --- LOGIC INSTRUCTIONS ---
void RLC();
void RRC();
void RAL();
void RAR();
void DAA();
void CMA();
void STC();
void CMC();
void _updateZSPflag(uint8_t result);
void ANA_Reg(uint8_t reg);
void ANA_Mem();
void XRA_Reg(uint8_t reg);
void XRA_Mem();
void ORA_Reg(uint8_t reg);
void ORA_Mem();
void CMP_Reg(uint8_t reg);
void CMP_Mem();
void ANI();
void XRI();
void ORI();
void CPI();

//--- BRANCH AND PROGRAM FLOW INSTRUCTIONS ---
void _genericRETURNonCOND(uint8_t cond);
void _genericJUMPonCOND(uint8_t cond);
void _genericCALLonCOND(uint8_t cond);
void RNZ();
void RZ();
void RNC();
void RC();
void RPO();
void RPE();
void RP();
void RM();
void RET();
void JNZ();
void JZ();
void JNC();
void JC();
void JPO();
void JPE();
void JP();
void JM();
void JMP();
void CNZ();
void CZ();
void CNC();
void CC();
void CPO();
void CPE();
void CP();
void CM();
void CALL();
void RST(uint16_t addr);
void PCHL();

// --- STACK, I/O AND MACHINE CONTROL INSTRUCTIONS ---
void NOP();
void HLT();
void POP(uint8_t *lb, uint8_t *hb);
void PUSH(uint8_t lb, uint8_t hb);
void OUT();
void IN();
void XTHL();
void DI();
void EI();
void SPHL();

#endif
