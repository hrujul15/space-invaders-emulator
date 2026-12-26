ins := src/cpu/instructions
cpu := src/cpu
flags := -march=native -O2 -flto

.PHONY:	clean all

all: i8080_test disassembler

i8080_test:
	gcc -I/src/cpu  $(flags) $(wildcard $(cpu)/*.c) $(wildcard $(ins)/*.c)  src/cpu/cpu.h -o i8080_test

disassembler:
	gcc -I/src/disassembler $(flags) src/disassembler/disassembler.c src/disassembler/disassembler.h -o disassembler


clean:
	rm -f i8080_test disassembler
