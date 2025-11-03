#include "PPU.h"

uint16_t PPU_CYCLE = 0;
int16_t SCANLINE = 0;
uint8_t FRAME_COMPLETE = 0;

uint8_t EVEN_ODD = 0;

void PPU_CLOCK(){
	PPU_CYCLE ++;
	if (PPU_CYCLE >= 341){
		PPU_CYCLE = 0;
		SCANLINE ++;
		if (SCANLINE >= 261){
			SCANLINE = -1;
			FRAME_COMPLETE = 1;
			EVEN_ODD = 1-EVEN_ODD;
		}
	}
	
	/*if (PPU_CYCLE < 256 && SCANLINE < 240){
		uint8_t color_id = rand() & 0x3f;
		Color c = (Color){PPU_RGB[color_id][0], PPU_RGB[color_id][1], PPU_RGB[color_id][2], 255};
		DrawRectangle(PPU_CYCLE*4, SCANLINE*4, 4, 4, c);
	}*/
	
	//Pre-render scanline
	if (SCANLINE == -1){
		//Sprite stuff
			/*TODO*/
		
		//Even odd skip
		if (EVEN_ODD && PPU_CYCLE == 239){
			SCANLINE = 0;
			PPU_CYCLE = 0;
		}
	}
	
	//Visible frame
	else if (SCANLINE <= 261){
		if (PPU_CYCLE <= 256){
			switch(PPU_CYCLE & 0x07){
				
				//inc. hori(vram) (unless PPU_CYCLE == 0)
				case 0x00:
					if (PPU_CYCLE!=0x00){
						//The coarse X component of v needs to be incremented when the next tile is reached. Bits 0-4 are incremented, with overflow toggling bit 10. This means that bits 0-4 count from 0 to 31 across a single nametable, and bit 10 selects the current nametable horizontally.
						if ((PPU_VRAM_ADDRESS & 0x001f) == 0x1f){
							PPU_VRAM_ADDRESS &= ~0x001f;
							PPU_VRAM_ADDRESS ^= 0x0400;
						} else {
							PPU_VRAM_ADDRESS ++;
						}
					}
					break;
				
				//Fetch Nametable
				case 0x01:
					break;
				
				//Fetch Attributetable
				case 0x03:
					break;
				
				//Fetch BG lsb
				case 0x05:
					break;
				
				//Fetch BG msb
				case 0x07:
					break;
			}
			//DrawRectangle( ... );
		} else {
			/*TODO*/
		}
		
		if (PPU_CYCLE == 256){
			if ((PPU_VRAM_ADDRESS & 0x7000) != 0x7000){        // if fine Y < 7
				PPU_VRAM_ADDRESS += 0x1000;                      // increment fine Y
			} else {
				PPU_VRAM_ADDRESS &= ~0x7000;                     // fine Y = 0
				int y = (PPU_VRAM_ADDRESS & 0x03E0) >> 5;        // let y = coarse Y
				if (y == 29){
					y = 0;                          // coarse Y = 0
					PPU_VRAM_ADDRESS ^= 0x0800;                    // switch vertical nametable
				} else if (y == 31) {
					y = 0;                          // coarse Y = 0, nametable not switched
				} else {
					y += 1;                         // increment coarse Y
				}
				PPU_VRAM_ADDRESS = (PPU_VRAM_ADDRESS & ~0x03E0) | (y << 5);     // put coarse Y back into v
			}
		}
	}
	
	
	if (SCANLINE == 241 && PPU_CYCLE == 1){
		PPUSTATUS |= PPUSTATUS_VBLANK;
		if (PPUCTRL & PPUCTRL_NMI_ON_VBLANK){
			CPU_NMI();
		}
	} else if (SCANLINE == -1 && PPU_CYCLE == 1){
		PPUSTATUS &= ~PPUSTATUS_VBLANK;
	}
	
	if (SCANLINE >= 257 && SCANLINE <= 320){
		OAMADDR = 0x00;
	}
}
