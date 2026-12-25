ins := src/cpu/instructions
cpu := src/cpu
flags := -march=x86-64-v3 -static -O2 -Wall -Wextra -Werror -flto
i8080_test:
	gcc -I/src/cpu  $(flags) $(wildcard $(cpu)/*.c) $(wildcard $(ins)/*.c)  src/cpu/cpu.h -o i8080_test

disassembler:
	gcc -I/src/disassembler $(flags) src/disassembler/disassembler.c src/disassembler/disassembler.h -o disassem

clean:
	rm i8080_test
