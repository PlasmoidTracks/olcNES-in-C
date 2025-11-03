#ifndef NES_H
#define NES_H

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

#include "VRAM.h"
#include "RAM.h"
#include "CARTRIDGE.h"
#include "BUS.h"
#include "CPU.h"
#include "PPU.h"

extern long SYSTEM_CLOCK;

void RESET();

void NES_CLOCK();


#endif
