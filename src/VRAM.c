#include "VRAM.h"

uint8_t PATTERNTABLE[0x2000];
uint8_t NAMETABLE[0x1000];
uint8_t PALETTE[0x20];
uint8_t OAM[0x100];

uint8_t PPUCTRL = 	0x00;	//0x2000
uint8_t PPUMASK = 	0x00;	//0x2001
uint8_t PPUSTATUS = 0x00;	//0x2002
uint8_t OAMADDR = 	0x00;	//0x2003
uint8_t OAMDATA = 	0x00;	//0x2004
// uint16_t PPUSCROLL = 0x0000;//0x2005
uint16_t PPUADDR = 	0x0000;	//0x2006
// uint8_t PPUDATA = 	0x00;	//0x2007
uint8_t OAMDMA = 	0x00;	//0x4014

//Background
uint16_t PPU_VRAM_ADDRESS = 0x0000;			// == PPUADDR $2006 ???
uint16_t PPU_TEMP_VRAM_ADDRESS = 0x0000;
uint8_t  PPU_FINE_X_SCROLL = 0x00;	//3 bits
uint8_t  PPU_WRITE_TOGGLE = 0x00;
uint16_t PPU_16_SHIFT_REGISTER[2] = {0x0000, 0x0000};
uint8_t  PPU_8_SHIFT_REGISTER[2] = {0x00, 0x00};

//Sprites
uint8_t PPU_PRIMARY_OAM[64];
uint8_t PPU_SECONDARY_OAM[8];
uint8_t PPU_LATCHES[8];
uint8_t PPU_COUNTERS[8];


//PPUCTRL
uint8_t PPUCTRL_NAMETABLE_ADDRESS = 0x03, PPUCTRL_VRAM_INCREMENT = 0x04, PPUCTRL_SPRITE_PATTERN = 0x08, 
        PPUCTRL_BACKGROUND_PATTERN = 0x10, PPUCTRL_SPRITE_SIZE = 0x20, PPUCTRL_PPU_SELECT = 0x40, PPUCTRL_NMI_ON_VBLANK = 0x80, 
        PPUCTRL_ADD_X_SCROLL = 0x01, PPUCTRL_ADD_Y_SCROLL = 0x02;

//PPUMASK
uint8_t PPUMASK_GRAYSCALE = 0x01, PPUMASK_SHOW_BACKGROUND_LEFT_8 = 0x02, PPUMASK_SCHOW_SPRITES_LEFT_8 = 0x04, PPUMASK_SHOW_BACKGROUND = 0x08, 
        PPUMASK_SHOW_SPRITES = 0x10, PPUMASK_EMPHASIZE_RED = 0x20, PPUMASK_EMPHASIZE_GREEN = 0x40, PPUMASK_EMPHASIZE_BLUE = 0x80;

//PPUSTATUS
uint8_t PPUSTATUS_OPEN_BUS = 0x17, PPUSTATUS_SPRITE_OVERFLOW = 0x20, PPUSTATUS_SPRITE_0_HIT = 0x40, PPUSTATUS_VBLANK = 0x80;


uint8_t PPU_ADDR_HIGH = 0;


uint8_t PPU_RGB[0x40][3] = {
    {84 , 84 , 84 }, {0  , 30 , 166}, {8  , 16 , 144}, {48 , 0  , 136}, {68 , 0  , 48 }, {92 , 0  , 48 }, {84 , 4  , 0  }, {60 , 24 , 0  }, 
    {32 , 42 , 0  }, {8  , 58 , 0  }, {0  , 64 , 0  }, {0  , 60 , 0  }, {0  , 50 , 60 }, {0  , 0  , 0  }, {0  , 0  , 0  }, {0  , 0  , 0  }, 
    
    {152, 150, 152}, {8  , 76 , 196}, {48 , 50 , 236}, {92 , 30 , 228}, {136, 20 , 100}, {160, 20 , 100}, {152, 34 , 32 }, {120, 60 , 0  }, 
    {84 , 90 , 0  }, {40 , 114, 0  }, {8  , 124, 0  }, {0  , 118, 40 }, {0  , 102, 120}, {0  , 0  , 0  }, {0  , 0  , 0  }, {0  , 0  , 0  }, 
    
    {236, 238, 236}, {76 , 154, 236}, {120, 124, 236}, {176, 98 , 236}, {228, 84 , 236}, {236, 88 , 180}, {236, 106, 100}, {212, 136, 32 }, 
    {160, 170, 0  }, {116, 196, 0  }, {76 , 208, 32 }, {56 , 180, 204}, {56 , 180, 204}, {60 , 60 , 60 }, {0  , 0  , 0  }, {0  , 0  , 0  }, 
    
    {236, 238, 236}, {168, 204, 236}, {188, 188, 236}, {212, 178, 236}, {236, 174, 236}, {236, 174, 212}, {236, 180, 176}, {228, 196, 144}, 
    {204, 210, 120}, {180, 222, 120}, {168, 226, 144}, {152, 226, 180}, {160, 214, 228}, {160, 162, 160}, {0  , 0  , 0  }, {0  , 0  , 0  }
};

