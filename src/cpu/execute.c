#include "cpu.h"
#define MEM_HL (((uint16_t)H << (uint16_t)8) | (uint16_t)L)

int execute(uint8_t instruction) {
  uint8_t hb = instruction >> 4;
  uint8_t lb = instruction & 0xF;
  PC++;
  switch (lb) {
  case 0x0:
    switch (hb) {
    case 0x0:
      NOP();
      break;
    case 0x1:
      NOP();
      break;
    case 0x2:
      NOP();
      break;
    case 0x3:
      NOP();
      break;
    case 0x4:
      MOV_Reg(&B, B);
      break;
    case 0x5:
      MOV_Reg(&D, B);
      break;
    case 0x6:
      MOV_Reg(&H, B);
      break;
    case 0x7:
      MOV_Mem(B);
      break;
    case 0x8:
      ADD_Reg(B);
      break;
    case 0x9:
      SUB_Reg(B);
      break;
    case 0xA:
      ANA_Reg(B);
      break;
    case 0xB:
      ORA_Reg(B);
      break;
    case 0xC:
      RNZ();
      break;
    case 0xD:
      RNC();
      break;
    case 0xE:
      RPO();
      break;
    case 0xF:
      RP();
      break;
    }
    break;
  case 0x1:

    switch (hb) {
    case 0x0:
      LXI(&C, &B);
      break;
    case 0x1:
      LXI(&E, &D);
      break;
    case 0x2:
      LXI(&L, &H);
      break;
    case 0x3:
      LXI_SP();
      break;
    case 0x4:
      MOV_Reg(&B, C);
      break;
    case 0x5:
      MOV_Reg(&D, C);
      break;
    case 0x6:
      MOV_Reg(&H, C);
      break;
    case 0x7:
      MOV_Mem(C);
      break;
    case 0x8:
      ADD_Reg(C);
      break;
    case 0x9:
      SUB_Reg(C);
      break;
    case 0xA:
      ANA_Reg(C);
      break;
    case 0xB:
      ORA_Reg(C);
      break;
    case 0xC:
      POP(&C, &B);
      break;
    case 0xD:
      POP(&E, &D);
      break;
    case 0xE:
      POP(&L, &H);
      break;
    case 0xF:
      POP(&FLAG, &A);
      // doesnt matter but for correctness sake
      // put the 1,3,5 bit to correct value even if
      // doesnt matter practically
      FLAG = _bit_set_to(FLAG, 1, 1);
      FLAG = _bit_set_to(FLAG, 3, 0);
      FLAG = _bit_set_to(FLAG, 5, 0);
      break;
    }
    break;
  case 0x2:

    switch (hb) {
    case 0x0:
      STAX(&C, &B);
      break;
    case 0x1:
      STAX(&E, &D);
      break;
    case 0x2:
      SHLD();
      break;
    case 0x3:
      STA();
      break;
    case 0x4:
      MOV_Reg(&B, D);
      break;
    case 0x5:
      MOV_Reg(&D, D);
      break;
    case 0x6:
      MOV_Reg(&H, D);
      break;
    case 0x7:
      MOV_Mem(D);
      break;
    case 0x8:
      ADD_Reg(D);
      break;
    case 0x9:
      SUB_Reg(D);
      break;
    case 0xA:
      ANA_Reg(D);
      break;
    case 0xB:
      ORA_Reg(D);
      break;
    case 0xC:
      JNZ();
      break;
    case 0xD:
      JNC();
      break;
    case 0xE:
      JPO();
      break;
    case 0xF:
      JP();
      break;
    }
    break;
  case 0x3:
    switch (hb) {
    case 0x0:
      INX(&C, &B);
      break;
    case 0x1:
      INX(&E, &D);
      break;
    case 0x2:
      INX(&L, &H);
      break;
    case 0x3:
      INX_SP();
      break;
    case 0x4:
      MOV_Reg(&B, E);
      break;
    case 0x5:
      MOV_Reg(&D, E);
      break;
    case 0x6:
      MOV_Reg(&H, E);
      break;
    case 0x7:
      MOV_Mem(E);
      break;
    case 0x8:
      ADD_Reg(E);
      break;
    case 0x9:
      SUB_Reg(E);
      break;
    case 0xA:
      ANA_Reg(E);
      break;
    case 0xB:
      ORA_Reg(E);
      break;
    case 0xC:
      JMP();
      break;
    case 0xD:
      OUT();
      break;
    case 0xE:
      XTHL();
      break;
    case 0xF:
      DI();
      break;
    }
    break;
  case 0x4:
    switch (hb) {
    case 0x0:

      INR_Reg(&B);

      break;
    case 0x1:
      INR_Reg(&D);
      break;
    case 0x2:
      INR_Reg(&H);
      break;
    case 0x3:
      INR_Mem();
      break;
    case 0x4:
      MOV_Reg(&B, H);
      break;
    case 0x5:
      MOV_Reg(&D, H);
      break;
    case 0x6:
      MOV_Reg(&H, H);
      break;
    case 0x7:
      MOV_Mem(H);
      break;
    case 0x8:
      ADD_Reg(H);
      break;
    case 0x9:
      SUB_Reg(H);
      break;
    case 0xA:
      ANA_Reg(H);
      break;
    case 0xB:
      ORA_Reg(H);
      break;
    case 0xC:
      CNZ();
      break;
    case 0xD:
      CNC();
      break;
    case 0xE:
      CPO();

      break;
    case 0xF:
      CP();

      break;
    }
    break;
  case 0x5:
    switch (hb) {
    case 0x0:
      DCR_Reg(&B);
      break;
    case 0x1:
      DCR_Reg(&D);
      break;
    case 0x2:
      DCR_Reg(&H);
      break;
    case 0x3:
      DCR_Mem();
      break;
    case 0x4:
      MOV_Reg(&B, L);
      break;
    case 0x5:
      MOV_Reg(&D, L);
      break;
    case 0x6:
      MOV_Reg(&H, L);
      break;
    case 0x7:
      MOV_Mem(L);
      break;
    case 0x8:
      ADD_Reg(L);
      break;
    case 0x9:
      SUB_Reg(L);
      break;
    case 0xA:
      ANA_Reg(L);
      break;
    case 0xB:
      ORA_Reg(L);
      break;
    case 0xC:
      PUSH(C, B);
      break;
    case 0xD:

      PUSH(E, D);
      break;
    case 0xE:
      PUSH(L, H);
      break;
    case 0xF:
      PUSH(FLAG, A);
      break;
    }
    break;
  case 0x6:
    switch (hb) {
    case 0x0:
      MVI_Reg(&B);
      break;
    case 0x1:
      MVI_Reg(&D);
      break;
    case 0x2:
      MVI_Reg(&H);
      break;
    case 0x3:
      MVI_Mem();
      break;
    case 0x4:
      MOV_Reg(&B, memory[MEM_HL]);
      break;
    case 0x5:
      MOV_Reg(&D, memory[MEM_HL]);
      break;
    case 0x6:
      MOV_Reg(&H, memory[MEM_HL]);
      break;
    case 0x7:
      HLT();
      break;
    case 0x8:
      ADD_Mem();
      break;
    case 0x9:
      SUB_Mem();
      break;
    case 0xA:
      ANA_Mem();
      break;
    case 0xB:
      ORA_Mem();
      break;
    case 0xC:
      ADI();
      break;
    case 0xD:
      SUI();
      break;
    case 0xE:
      ANI();
      break;
    case 0xF:
      ORI();
      break;
    }
    break;
  case 0x7:
    switch (hb) {
    case 0x0:
      RLC();
      break;
    case 0x1:
      RAL();
      break;
    case 0x2:
      DAA();
      break;
    case 0x3:
      STC();
      break;
    case 0x4:
      MOV_Reg(&B, A);
      break;
    case 0x5:
      MOV_Reg(&D, A);
      break;
    case 0x6:
      MOV_Reg(&H, A);
      break;
    case 0x7:
      MOV_Mem(A);
      break;
    case 0x8:
      ADD_Reg(A);
      break;
    case 0x9:
      SUB_Reg(A);
      break;
    case 0xA:
      ANA_Reg(A);
      break;
    case 0xB:
      ORA_Reg(A);
      break;
    case 0xC:
      RST(0x0000);
      break;
    case 0xD:
      RST(0x0010);
      break;
    case 0xE:
      RST(0x0020);
      break;
    case 0xF:
      RST(0x0030);
      break;
    }
    break;
  case 0x8:
    switch (hb) {
    case 0x0:
      NOP();
      break;
    case 0x1:
      NOP();
      break;
    case 0x2:
      NOP();
      break;
    case 0x3:
      NOP();
      break;
    case 0x4:
      MOV_Reg(&C, B);
      break;
    case 0x5:
      MOV_Reg(&E, B);
      break;
    case 0x6:
      MOV_Reg(&L, B);
      break;
    case 0x7:
      MOV_Reg(&A, B);
      break;
    case 0x8:
      ADC_Reg(B);
      break;
    case 0x9:
      SBB_Reg(B);
      break;
    case 0xA:
      XRA_Reg(B);
      break;
    case 0xB:
      CMP_Reg(B);
      break;
    case 0xC:
      RZ();
      break;
    case 0xD:
      RC();
      break;
    case 0xE:
      RPE();
      break;
    case 0xF:
      RM();
      break;
    }
    break;
  case 0x9:
    switch (hb) {
    case 0x0:
      DAD(&C, &B);
      break;
    case 0x1:
      DAD(&E, &D);
      break;
    case 0x2:
      DAD(&L, &H);
      break;
    case 0x3:
      DAD_SP();
      break;
    case 0x4:
      MOV_Reg(&C, C);
      break;
    case 0x5:
      MOV_Reg(&E, C);
      break;
    case 0x6:
      MOV_Reg(&L, C);
      break;
    case 0x7:
      MOV_Reg(&A, C);
      break;
    case 0x8:
      ADC_Reg(C);
      break;
    case 0x9:
      SBB_Reg(C);
      break;
    case 0xA:
      XRA_Reg(C);
      break;
    case 0xB:
      CMP_Reg(C);
      break;
    case 0xC:
      RET();
      break;
    case 0xD:
      RET();
      break;
    case 0xE:
      PCHL();
      break;
    case 0xF:
      SPHL();
      break;
    }
    break;
  case 0xA:
    switch (hb) {
    case 0x0:
      LDAX(&C, &B);
      break;
    case 0x1:
      LDAX(&E, &D);
      break;
    case 0x2:
      LHLD();
      break;
    case 0x3:
      LDA();
      break;
    case 0x4:
      MOV_Reg(&C, D);
      break;
    case 0x5:
      MOV_Reg(&E, D);
      break;
    case 0x6:
      MOV_Reg(&L, D);
      break;
    case 0x7:
      MOV_Reg(&A, D);
      break;
    case 0x8:
      ADC_Reg(D);
      break;
    case 0x9:
      SBB_Reg(D);
      break;
    case 0xA:
      XRA_Reg(D);
      break;
    case 0xB:
      CMP_Reg(D);
      break;
    case 0xC:
      JZ();
      break;
    case 0xD:
      JC();
      break;
    case 0xE:
      JPE();
      break;
    case 0xF:
      JM();
      break;
    }
    break;
  case 0xB:
    switch (hb) {
    case 0x0:
      DCX(&C, &B);
      break;
    case 0x1:
      DCX(&E, &D);
      break;
    case 0x2:
      DCX(&L, &H);
      break;
    case 0x3:
      DCX_SP();
      break;
    case 0x4:
      MOV_Reg(&C, E);
      break;
    case 0x5:
      MOV_Reg(&E, E);
      break;
    case 0x6:
      MOV_Reg(&L, E);
      break;
    case 0x7:
      MOV_Reg(&A, E);
      break;
    case 0x8:
      ADC_Reg(E);
      break;
    case 0x9:
      SBB_Reg(E);
      break;
    case 0xA:
      XRA_Reg(E);
      break;
    case 0xB:
      CMP_Reg(E);
      break;
    case 0xC:
      JMP();

      break;
    case 0xD:
      IN();
      break;
    case 0xE:
      XCHG();
      break;
    case 0xF:
      EI();
      break;
    }
    break;
  case 0xC:
    switch (hb) {
    case 0x0:
      INR_Reg(&C);
      break;
    case 0x1:
      INR_Reg(&E);
      break;
    case 0x2:
      INR_Reg(&L);
      break;
    case 0x3:
      INR_Reg(&A);
      break;
    case 0x4:
      MOV_Reg(&C, H);
      break;
    case 0x5:
      MOV_Reg(&E, H);
      break;
    case 0x6:
      MOV_Reg(&L, H);
      break;
    case 0x7:
      MOV_Reg(&A, H);
      break;
    case 0x8:
      ADC_Reg(H);
      break;
    case 0x9:
      SBB_Reg(H);
      break;
    case 0xA:
      XRA_Reg(H);
      break;
    case 0xB:
      CMP_Reg(H);
      break;
    case 0xC:
      CZ();
      break;
    case 0xD:
      CC();
      break;
    case 0xE:
      CPE();
      break;
    case 0xF:
      CM();
      break;
    }
    break;
  case 0xD:
    switch (hb) {
    case 0x0:
      DCR_Reg(&C);
      break;
    case 0x1:
      DCR_Reg(&E);
      break;
    case 0x2:
      DCR_Reg(&L);
      break;
    case 0x3:
      DCR_Reg(&A);
      break;
    case 0x4:
      MOV_Reg(&C, L);
      break;
    case 0x5:
      MOV_Reg(&E, L);
      break;
    case 0x6:
      MOV_Reg(&L, L);
      break;
    case 0x7:
      MOV_Reg(&A, L);
      break;
    case 0x8:
      ADC_Reg(L);
      break;
    case 0x9:
      SBB_Reg(L);
      break;
    case 0xA:
      XRA_Reg(L);
      break;
    case 0xB:
      CMP_Reg(L);
      break;
    case 0xC:
      CALL();
      break;
    case 0xD:
      CALL();
      break;
    case 0xE:
      CALL();
      break;
    case 0xF:
      CALL();
      break;
    }
    break;
  case 0xE:
    switch (hb) {
    case 0x0:
      MVI_Reg(&C);
      break;
    case 0x1:
      MVI_Reg(&E);
      break;
    case 0x2:
      MVI_Reg(&L);
      break;
    case 0x3:
      MVI_Reg(&A);
      break;
    case 0x4:
      MOV_Reg(&C, memory[MEM_HL]);
      break;
    case 0x5:
      MOV_Reg(&E, memory[MEM_HL]);
      break;
    case 0x6:
      MOV_Reg(&L, memory[MEM_HL]);
      break;
    case 0x7:
      MOV_Reg(&A, memory[MEM_HL]);
      break;
    case 0x8:
      ADC_Mem();
      break;
    case 0x9:
      SBB_Mem();
      break;
    case 0xA:
      XRA_Mem();
      break;
    case 0xB:
      CMP_Mem();
      break;
    case 0xC:
      ACI();
      break;
    case 0xD:
      SBI();
      break;
    case 0xE:
      XRI();
      break;
    case 0xF:
      CPI();
      break;
    }
    break;
  case 0xF:
    switch (hb) {
    case 0x0:
      RRC();
      break;
    case 0x1:
      RAR();
      break;
    case 0x2:
      CMA();
      break;
    case 0x3:
      CMC();
      break;
    case 0x4:
      MOV_Reg(&C, A);
      break;
    case 0x5:
      MOV_Reg(&E, A);
      break;
    case 0x6:
      MOV_Reg(&L, A);
      break;
    case 0x7:

      MOV_Reg(&A, A);

      break;
    case 0x8:
      ADC_Reg(A);
      break;
    case 0x9:
      SBB_Reg(A);
      break;
    case 0xA:
      XRA_Reg(A);
      break;
    case 0xB:
      CMP_Reg(A);
      break;
    case 0xC:
      RST(0x0008);
      break;
    case 0xD:
      RST(0x0018);
      break;
    case 0xE:
      RST(0x0028);
      break;
    case 0xF:
      RST(0x0038);
      break;
    }
    break;
  default:
    return -1;
  }
  return 0;
}
