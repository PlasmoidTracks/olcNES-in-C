#ifndef BUS_H
#define BUS_H

#include <stdint.h>
#include "RAM.h"
#include "VRAM.h"
#include "CARTRIDGE.h"

uint8_t PPU_READ(uint16_t address);
void PPU_WRITE(uint16_t address, uint8_t data);

uint8_t CPU_READ(uint16_t address);
void CPU_WRITE(uint16_t address, uint8_t data);


#endif
