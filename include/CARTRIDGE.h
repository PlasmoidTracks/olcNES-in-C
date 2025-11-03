#ifndef CARTRIDGE_H
#define CARTRIDGE_H

#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

extern uint8_t* ROM_PRG;
extern uint8_t* ROM_CHR;

extern uint8_t ROM_PRG_SIZE;
extern uint8_t ROM_CHR_SIZE;
extern uint8_t FLAG_6, FLAG_7, FLAG_8, FLAG_9, FLAG_10;
extern uint8_t MAPPER;
extern uint8_t MIRRORING, BATTERY_PACKED_PGR_RAM, TRAINER, IGNORE_MIRRORING_CONTROL;	//FLAG_6
extern uint8_t VS_UNISYSTEM, PLAYCHOICE_10, NES2_0;	//FLAG_7
extern uint8_t PGR_RAM_SIZE;	//FLAG_8
extern uint8_t TV_SYSTEM;		//FLAG_9
extern uint8_t TV_SYSTEM_EXT, PGR_RAM, BUS_CONFLICTS;	//FLAG_10

void MOUNT(char* path);

void DUMP_ROM();


#endif


