#include "NES.h"

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

#include "VRAM.h"
#include "RAM.h"
#include "CARTRIDGE.h"
#include "BUS.h"
#include "CPU.h"
#include "PPU.h"

long SYSTEM_CLOCK = 0;

void RESET(){
	CPU_RES();
	//RAM_RESET();
}

void NES_CLOCK(){
	PPU_CLOCK();
	if (SYSTEM_CLOCK % 3 == 0){
		CPU_CYCLE++;
		if (EXECUTION_CYCLES <= 0){
			CPU_CLOCK();
		}
		EXECUTION_CYCLES--;
	}
	SYSTEM_CLOCK++;
}

