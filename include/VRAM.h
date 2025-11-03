#ifndef VRAM_H
#define VRAM_H

#include <stdint.h>

extern uint8_t PATTERNTABLE[0x2000];
extern uint8_t NAMETABLE[0x1000];
extern uint8_t PALETTE[0x20];
extern uint8_t OAM[0x100]; 	//Object Attribute Memory

extern uint8_t PPUCTRL;	//0x2000
extern uint8_t PPUMASK;	//0x2001
extern uint8_t PPUSTATUS;	//0x2002
extern uint8_t OAMADDR;	//0x2003
extern uint8_t OAMDATA;	//0x2004
//extern uint16_t PPUSCROLL;//0x2005
extern uint16_t PPUADDR;	//0x2006
//extern uint8_t PPUDATA;	//0x2007
extern uint8_t OAMDMA;	//0x4014

//Background
extern uint16_t PPU_VRAM_ADDRESS;			// == PPUADDR $2006 ???
extern uint16_t PPU_TEMP_VRAM_ADDRESS;
extern uint8_t  PPU_FINE_X_SCROLL;	//3 bits
extern uint8_t  PPU_WRITE_TOGGLE;
extern uint16_t PPU_16_SHIFT_REGISTER[2];
extern uint8_t  PPU_8_SHIFT_REGISTER[2];

//Sprites
extern uint8_t PPU_PRIMARY_OAM[64];
extern uint8_t PPU_SECONDARY_OAM[8];
extern uint8_t PPU_LATCHES[8];
extern uint8_t PPU_COUNTERS[8];


//PPUCTRL
extern uint8_t PPUCTRL_NAMETABLE_ADDRESS, PPUCTRL_VRAM_INCREMENT, PPUCTRL_SPRITE_PATTERN, 
		PPUCTRL_BACKGROUND_PATTERN, PPUCTRL_SPRITE_SIZE, PPUCTRL_PPU_SELECT, PPUCTRL_NMI_ON_VBLANK, 
		PPUCTRL_ADD_X_SCROLL, PPUCTRL_ADD_Y_SCROLL;

//PPUMASK
extern uint8_t PPUMASK_GRAYSCALE, PPUMASK_SHOW_BACKGROUND_LEFT_8, PPUMASK_SCHOW_SPRITES_LEFT_8, PPUMASK_SHOW_BACKGROUND, 
		PPUMASK_SHOW_SPRITES, PPUMASK_EMPHASIZE_RED, PPUMASK_EMPHASIZE_GREEN, PPUMASK_EMPHASIZE_BLUE;

//PPUSTATUS
extern uint8_t PPUSTATUS_OPEN_BUS, PPUSTATUS_SPRITE_OVERFLOW, PPUSTATUS_SPRITE_0_HIT, PPUSTATUS_VBLANK;


extern uint8_t PPU_ADDR_HIGH;


extern uint8_t PPU_RGB[0x40][3];


#endif
