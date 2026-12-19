#include "stdint.h"
#include "stdio.h"
#include "stdlib.h"
void disassemble(unsigned char *code, int fileSize) {
  int PC = 0;
  while (PC < fileSize) {
    int opbytes = 1;
    printf("%04x ", PC);
    uint8_t hb = code[PC] >> 4;
    uint8_t lb = code[PC] & 0xF;
    switch (lb) {
    case 0x0:
      switch (hb) {
      case 0x0:
        printf("NOP");
        break;
      case 0x1:
        printf("NOP");
        break;
      case 0x2:
        printf("NOP");
        break;
      case 0x3:
        printf("NOP");
        break;
      case 0x4:
        printf("MOV  B, B");
        break;
      case 0x5:
        printf("MOV  D, B");
        break;
      case 0x6:
        printf("MOV  H, B");
        break;
      case 0x7:
        printf("MOV  M, B");
        break;
      case 0x8:
        printf("ADD  B");
        break;
      case 0x9:
        printf("SUB  B");
        break;
      case 0xA:
        printf("ANA  B");
        break;
      case 0xB:
        printf("ORA  B");
        break;
      case 0xC:
        printf("RNZ");
        break;
      case 0xD:
        printf("RNC");
        break;
      case 0xE:
        printf("RPO");
        break;
      case 0xF:
        printf("RP");
        break;
      }
      break;
    case 0x1:
      switch (hb) {
      case 0x0:
        printf("LXI  B, %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0x1:
        printf("LXI  D, %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0x2:
        printf("LXI  H, %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0x3:
        printf("LXI SP, %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0x4:
        printf("MOV  B, C");
        break;
      case 0x5:
        printf("MOV  D, C");
        break;
      case 0x6:
        printf("MOV  H, C");
        break;
      case 0x7:
        printf("MOV  M, C");
        break;
      case 0x8:
        printf("ADD  C");
        break;
      case 0x9:
        printf("SUB  C");
        break;
      case 0xA:
        printf("ANA  C");
        break;
      case 0xB:
        printf("ORA  C");
        break;
      case 0xC:
        printf("POP  B");
        break;
      case 0xD:
        printf("POP  D");
        break;
      case 0xE:
        printf("POP  H");
        break;
      case 0xF:
        printf("POP  PSW");
        break;
      }
      break;
    case 0x2:
      switch (hb) {
      case 0x0:
        printf("STAX B");
        break;
      case 0x1:
        printf("STAX D");
        break;
      case 0x2:
        printf("SHLD %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0x3:
        printf("STA  %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0x4:
        printf("MOV  B, D");
        break;
      case 0x5:
        printf("MOV  D, D");
        break;
      case 0x6:
        printf("MOV  H, D");
        break;
      case 0x7:
        printf("MOV  M, D");
        break;
      case 0x8:
        printf("ADD  D");
        break;
      case 0x9:
        printf("SUB  D");
        break;
      case 0xA:
        printf("ANA  D");
        break;
      case 0xB:
        printf("ORA  D");
        break;
      case 0xC:
        printf("JNZ  %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0xD:
        printf("JNC  %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0xE:
        printf("JPO  %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0xF:
        printf("JP   %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      }
      break;
    case 0x3:
      switch (hb) {
      case 0x0:
        printf("INX  B");
        break;
      case 0x1:
        printf("INX  D");
        break;
      case 0x2:
        printf("INX  H");
        break;
      case 0x3:
        printf("INX SP");
        break;
      case 0x4:
        printf("MOV  B, E");
        break;
      case 0x5:
        printf("MOV  D, E");
        break;
      case 0x6:
        printf("MOV  H, E");
        break;
      case 0x7:
        printf("MOV  M, E");
        break;
      case 0x8:
        printf("ADD  E");
        break;
      case 0x9:
        printf("SUB  E");
        break;
      case 0xA:
        printf("ANA  E");
        break;
      case 0xB:
        printf("ORA  E");
        break;
      case 0xC:
        printf("JMP  %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0xD:
        printf("OUT  %02xH", code[PC + 1]);
        opbytes = 2;
        break;
      case 0xE:
        printf("XTHL");
        break;
      case 0xF:
        printf("DI");
        break;
      }
      break;
    case 0x4:
      switch (hb) {
      case 0x0:
        printf("INR  B");
        break;
      case 0x1:
        printf("INR  D");
        break;
      case 0x2:
        printf("INR  H");
        break;
      case 0x3:
        printf("INR  M");
        break;
      case 0x4:
        printf("MOV  B, H");
        break;
      case 0x5:
        printf("MOV  D, H");
        break;
      case 0x6:
        printf("MOV  H, H");
        break;
      case 0x7:
        printf("MOV  M, H");
        break;
      case 0x8:
        printf("ADD  H");
        break;
      case 0x9:
        printf("SUB  H");
        break;
      case 0xA:
        printf("ANA  H");
        break;
      case 0xB:
        printf("ORA  H");
        break;
      case 0xC:
        printf("CNZ  %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0xD:
        printf("CNC  %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0xE:
        printf("CPO  %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0xF:
        printf("CP   %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      }
      break;
    case 0x5:
      switch (hb) {
      case 0x0:
        printf("DCR  B");
        break;
      case 0x1:
        printf("DCR  D");
        break;
      case 0x2:
        printf("DCR  H");
        break;
      case 0x3:
        printf("DCR  M");
        break;
      case 0x4:
        printf("MOV  B, L");
        break;
      case 0x5:
        printf("MOV  D, L");
        break;
      case 0x6:
        printf("MOV  H, L");
        break;
      case 0x7:
        printf("MOV  M, L");
        break;
      case 0x8:
        printf("ADD  L");
        break;
      case 0x9:
        printf("SUB  L");
        break;
      case 0xA:
        printf("ANA  L");
        break;
      case 0xB:
        printf("ORA  L");
        break;
      case 0xC:
        printf("PUSH B");
        break;
      case 0xD:
        printf("PUSH D");
        break;
      case 0xE:
        printf("PUSH H");
        break;
      case 0xF:
        printf("PUSH PSW");
        break;
      }
      break;
    case 0x6:
      switch (hb) {
      case 0x0:
        printf("MVI  B, %02xH", code[PC + 1]);
        opbytes = 2;
        break;
      case 0x1:
        printf("MVI  D, %02xH", code[PC + 1]);
        opbytes = 2;
        break;
      case 0x2:
        printf("MVI  H, %02xH", code[PC + 1]);
        opbytes = 2;
        break;
      case 0x3:
        printf("MVI  M, %02xH", code[PC + 1]);
        opbytes = 2;
        break;
      case 0x4:
        printf("MOV  B, M");
        break;
      case 0x5:
        printf("MOV  D, M");
        break;
      case 0x6:
        printf("MOV  H, M");
        break;
      case 0x7:
        printf("HLT");
        break;
      case 0x8:
        printf("ADD  M");
        break;
      case 0x9:
        printf("SUB  M");
        break;
      case 0xA:
        printf("ANA  M");
        break;
      case 0xB:
        printf("ORA  M");
        break;
      case 0xC:
        printf("ADI  %02xH", code[PC + 1]);
        opbytes = 2;
        break;
      case 0xD:
        printf("SUI  %02xH", code[PC + 1]);
        opbytes = 2;
        break;
      case 0xE:
        printf("ANI  %02xH", code[PC + 1]);
        opbytes = 2;
        break;
      case 0xF:
        printf("ORI  %02xH", code[PC + 1]);
        opbytes = 2;
        break;
      }
      break;
    case 0x7:
      switch (hb) {
      case 0x0:
        printf("RLC");
        break;
      case 0x1:
        printf("RAL");
        break;
      case 0x2:
        printf("DAA");
        break;
      case 0x3:
        printf("STC");
        break;
      case 0x4:
        printf("MOV  B, A");
        break;
      case 0x5:
        printf("MOV  D, A");
        break;
      case 0x6:
        printf("MOV  H, A");
        break;
      case 0x7:
        printf("MOV  M, A");
        break;
      case 0x8:
        printf("ADD  A");
        break;
      case 0x9:
        printf("SUB  A");
        break;
      case 0xA:
        printf("ANA  A");
        break;
      case 0xB:
        printf("ORA  A");
        break;
      case 0xC:
        printf("RST  0");
        break;
      case 0xD:
        printf("RST  2");
        break;
      case 0xE:
        printf("RST  4");
        break;
      case 0xF:
        printf("RST  6");
        break;
      }
      break;
    case 0x8:
      switch (hb) {
      case 0x0:
        printf("NOP");
        break;
      case 0x1:
        printf("NOP");
        break;
      case 0x2:
        printf("NOP");
        break;
      case 0x3:
        printf("NOP");
        break;
      case 0x4:
        printf("MOV  C, B");
        break;
      case 0x5:
        printf("MOV  E, B");
        break;
      case 0x6:
        printf("MOV  L, B");
        break;
      case 0x7:
        printf("MOV  A, B");
        break;
      case 0x8:
        printf("ADC  B");
        break;
      case 0x9:
        printf("SBB  B");
        break;
      case 0xA:
        printf("XRA  B");
        break;
      case 0xB:
        printf("CMP  B");
        break;
      case 0xC:
        printf("RZ");
        break;
      case 0xD:
        printf("RC");
        break;
      case 0xE:
        printf("RPE");
        break;
      case 0xF:
        printf("RM");
        break;
      }
      break;
    case 0x9:
      switch (hb) {
      case 0x0:
        printf("DAD  B");
        break;
      case 0x1:
        printf("DAD  D");
        break;
      case 0x2:
        printf("DAD  H");
        break;
      case 0x3:
        printf("DAD SP");
        break;
      case 0x4:
        printf("MOV  C, C");
        break;
      case 0x5:
        printf("MOV  E, C");
        break;
      case 0x6:
        printf("MOV  L, C");
        break;
      case 0x7:
        printf("MOV  A, C");
        break;
      case 0x8:
        printf("ADC  C");
        break;
      case 0x9:
        printf("SBB  C");
        break;
      case 0xA:
        printf("XRA  C");
        break;
      case 0xB:
        printf("CMP  C");
        break;
      case 0xC:
        printf("RET");
        break;
      case 0xD:
        printf("RET; ILLEGAL OPCODE!");
        break;
      case 0xE:
        printf("PCHL");
        break;
      case 0xF:
        printf("SPHL");
        break;
      }
      break;
    case 0xA:
      switch (hb) {
      case 0x0:
        printf("LDAX B");
        break;
      case 0x1:
        printf("LDAX D");
        break;
      case 0x2:
        printf("LHLD %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0x3:
        printf("LDA  %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0x4:
        printf("MOV  C, D");
        break;
      case 0x5:
        printf("MOV  E, D");
        break;
      case 0x6:
        printf("MOV  L, D");
        break;
      case 0x7:
        printf("MOV  A, D");
        break;
      case 0x8:
        printf("ADC  D");
        break;
      case 0x9:
        printf("SBB  D");
        break;
      case 0xA:
        printf("XRA  D");
        break;
      case 0xB:
        printf("CMP  D");
        break;
      case 0xC:
        printf("JZ   %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0xD:
        printf("JC   %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0xE:
        printf("JPE  %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0xF:
        printf("JM   %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      }
      break;
    case 0xB:
      switch (hb) {
      case 0x0:
        printf("DCX  B");
        break;
      case 0x1:
        printf("DCX  D");
        break;
      case 0x2:
        printf("DCX  H");
        break;
      case 0x3:
        printf("DCX SP");
        break;
      case 0x4:
        printf("MOV  C, E");
        break;
      case 0x5:
        printf("MOV  E, E");
        break;
      case 0x6:
        printf("MOV  L, E");
        break;
      case 0x7:
        printf("MOV  A, E");
        break;
      case 0x8:
        printf("ADC  E");
        break;
      case 0x9:
        printf("SBB  E");
        break;
      case 0xA:
        printf("XRA  E");
        break;
      case 0xB:
        printf("CMP  E");
        break;
      case 0xC:
        printf("JMP  %02x%02xH; ILLEGAL OPCODE!", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0xD:
        printf("IN   %02xH", code[PC + 1]);
        opbytes = 2;
        break;
      case 0xE:
        printf("XCHG");
        break;
      case 0xF:
        printf("EI");
        break;
      }
      break;
    case 0xC:
      switch (hb) {
      case 0x0:
        printf("INR  C");
        break;
      case 0x1:
        printf("INR  E");
        break;
      case 0x2:
        printf("INR  L");
        break;
      case 0x3:
        printf("INR  A");
        break;
      case 0x4:
        printf("MOV  C, H");
        break;
      case 0x5:
        printf("MOV  E, H");
        break;
      case 0x6:
        printf("MOV  L, H");
        break;
      case 0x7:
        printf("MOV  A, H");
        break;
      case 0x8:
        printf("ADC  H");
        break;
      case 0x9:
        printf("SBB  H");
        break;
      case 0xA:
        printf("XRA  H");
        break;
      case 0xB:
        printf("CMP  H");
        break;
      case 0xC:
        printf("CZ   %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0xD:
        printf("CC   %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0xE:
        printf("CPE  %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0xF:
        printf("CM   %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      }
      break;
    case 0xD:
      switch (hb) {
      case 0x0:
        printf("DCR  C");
        break;
      case 0x1:
        printf("DCR  E");
        break;
      case 0x2:
        printf("DCR  L");
        break;
      case 0x3:
        printf("DCR  A");
        break;
      case 0x4:
        printf("MOV  C, L");
        break;
      case 0x5:
        printf("MOV  E, L");
        break;
      case 0x6:
        printf("MOV  L, L");
        break;
      case 0x7:
        printf("MOV  A, L");
        break;
      case 0x8:
        printf("ADC  L");
        break;
      case 0x9:
        printf("SBB  L");
        break;
      case 0xA:
        printf("XRA  L");
        break;
      case 0xB:
        printf("CMP  L");
        break;
      case 0xC:
        printf("CALL %02x%02xH", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0xD:
        printf("CALL %02x%02xH; ILLEGAL OPCODE!", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0xE:
        printf("CALL %02x%02xH; ILLEGAL OPCODE!", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      case 0xF:
        printf("CALL %02x%02xH; ILLEGAL OPCODE!", code[PC + 2], code[PC + 1]);
        opbytes = 3;
        break;
      }
      break;
    case 0xE:
      switch (hb) {
      case 0x0:
        printf("MVI  C, %02xH", code[PC + 1]);
        opbytes = 2;
        break;
      case 0x1:
        printf("MVI  E, %02xH", code[PC + 1]);
        opbytes = 2;
        break;
      case 0x2:
        printf("MVI  L, %02xH", code[PC + 1]);
        opbytes = 2;
        break;
      case 0x3:
        printf("MVI  A, %02xH", code[PC + 1]);
        opbytes = 2;
        break;
      case 0x4:
        printf("MOV  C, M");
        break;
      case 0x5:
        printf("MOV  E, M");
        break;
      case 0x6:
        printf("MOV  L, M");
        break;
      case 0x7:
        printf("MOV  A, M");
        break;
      case 0x8:
        printf("ADC  M");
        break;
      case 0x9:
        printf("SBB  M");
        break;
      case 0xA:
        printf("XRA  M");
        break;
      case 0xB:
        printf("CMP  M");
        break;
      case 0xC:
        printf("ACI  %02xH", code[PC + 1]);
        opbytes = 2;
        break;
      case 0xD:
        printf("SBI  %02xH", code[PC + 1]);
        opbytes = 2;
        break;
      case 0xE:
        printf("XRI  %02xH", code[PC + 1]);
        opbytes = 2;
        break;
      case 0xF:
        printf("CPI  %02xH", code[PC + 1]);
        opbytes = 2;
        break;
      }
      break;
    case 0xF:
      switch (hb) {
      case 0x0:
        printf("RRC");
        break;
      case 0x1:
        printf("RAR");
        break;
      case 0x2:
        printf("CMA");
        break;
      case 0x3:
        printf("CMC");
        break;
      case 0x4:
        printf("MOV  C, A");
        break;
      case 0x5:
        printf("MOV  E, A");
        break;
      case 0x6:
        printf("MOV  L, A");
        break;
      case 0x7:
        printf("MOV  A, A");
        break;
      case 0x8:
        printf("ADC  A");
        break;
      case 0x9:
        printf("SBB  A");
        break;
      case 0xA:
        printf("XRA  A");
        break;
      case 0xB:
        printf("CMP  A");
        break;
      case 0xC:
        printf("RST  1");
        break;
      case 0xD:
        printf("RST  3");
        break;
      case 0xE:
        printf("RST  5");
        break;
      case 0xF:
        printf("RST  7");
        break;
      }
      break;
    default:
      printf("NOT IMPLEMENTED");
      return;
    }
    printf("\n");
    PC += opbytes;
  }
}

int main(int argc, char **argv) {
  FILE *f = fopen(argv[1], "rb");
  if (f == NULL) {
    printf("error: Couldn't open %s\n", argv[1]);
    return 1;
  }

  // Get the file size and read it into a memory buffer
  fseek(f, 0L, SEEK_END);
  int fsize = ftell(f);
  fseek(f, 0L, SEEK_SET);

  unsigned char *buffer = calloc(fsize, 1);

  fread(buffer, fsize, 1, f);
  fclose(f);
  disassemble(buffer, fsize);
}
