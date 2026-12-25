#include "cpu.h"
#include "stdio.h"

int main(int argc, char **argv) {
  if (argc < 2) {
    printf("Provide a file!\n");
    return 1;
  }
  int offset = 0x100;
  PC = offset;
  FILE *f = fopen(argv[1], "rb");
  if (f == NULL) {
    printf("error: Couldn't open %s\n", argv[1]);
    return 1;
  }

  // Get the file size and read it into a memory buffer
  fseek(f, 0L, SEEK_END);
  int fsize = ftell(f);
  fseek(f, 0L, SEEK_SET);

  fread(memory + offset, fsize, 1, f);
  fclose(f);

  //  for test only
  memory[0x0000] = 0x76;
  memory[0x0005] = 0xc9;

  while (PC < fsize + offset) {
    CLOCK = 0;
    if (HALT) {
      return 0;
    }
    if (PC == 0x0005) {
      if (C == 2) {
        printf("%c", E);
      }
      if (C == 9) {
        uint16_t addr = (((uint16_t)D << (uint16_t)8) | E);
        while (memory[addr] != '$') {
          printf("%c", memory[addr]);
          addr++;
        }
      }
    }
    int code = execute(memory[PC]);
    if (code == -1) {
      printf("Invalid instruction, exiting!\n");
      return 1;
    }
    // struct timespec wt = {.tv_sec = 0, .tv_nsec = 50 * 100000};
    // nanosleep(&wt, NULL);
  }
  printf("\n");
  return 0;
}
