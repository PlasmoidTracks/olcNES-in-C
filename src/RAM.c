#include "RAM.h"

uint8_t RAM[0x10000];

void RAM_RESET(){
	for(int i = 0; i < 0x10000; i++){
		RAM[i] = 0x00;
	}
}

void RAM_DUMP(){
	printf("/================\\ \n");
	printf("|    RAM_DUMP    | \n");
	printf("|________________| \n");
	for(int i = 0; i < 0x10000; i++){
		if (RAM[i] == 0x00){continue;}
		printf("|[0x%.4x] - 0x%.2x | \n", i, RAM[i]);
	}
	printf("\\================/ \n");
}

/*
uint8_t CPU_READ(uint16_t address){
	return RAM[address & 0x1fff];
}

void CPU_WRITE(uint16_t address, uint8_t data){
	RAM[address] = data;
}
*/

