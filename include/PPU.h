#ifndef PPU_H
#define PPU_H

#include <stdint.h>
#include "VRAM.h"
#include "CPU.h"

extern uint16_t PPU_CYCLE;
extern int16_t SCANLINE;
extern uint8_t FRAME_COMPLETE;

extern uint8_t EVEN_ODD;

void PPU_CLOCK();

#endif
