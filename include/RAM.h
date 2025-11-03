#ifndef RAM_H
#define RAM_H

#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

extern uint8_t RAM[0x10000];

void RAM_RESET();

void RAM_DUMP();

/*
uint8_t CPU_READ(uint16_t address);

void CPU_WRITE(uint16_t address, uint8_t data);
*/

#endif
