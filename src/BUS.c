#include "BUS.h"
#include "CONTROLLER.h"

uint8_t PPU_READ(uint16_t address){
	//Pattern table 0/1, mapped to ROM_CHR
	if (address <= 0x1fff) {
		return ROM_CHR[address];
	}
	
	//Nametable	$2000 - $2fff mirrored until $3eff (+ Attribute table)
	else if (address <= 0x3eff) {
		if (MIRRORING == 0){	//Vertical mirroring
			//0x2000 = 0x2800, 0x2400 = 0x2c00 ?
			uint16_t offset = ((PPUCTRL & PPUCTRL_NAMETABLE_ADDRESS) * 0x0400) & 0xf7ff;
			return NAMETABLE[(address & 0x07ff) + offset];
		} else {				//Horizontal mirroring
			//0x2000 = 0x2400, 0x2800 = 0x2c00 ?
			uint16_t offset = ((PPUCTRL & PPUCTRL_NAMETABLE_ADDRESS) * 0x0400) & 0x0800;
			return NAMETABLE[(address & 0x07ff) + offset];
		}
	}
	
	//Palette $3f00 - $3f1f mirrored until $3fff
	else if (address <= 0x3fff) {
		if (address % 0x04 == 0x00){return PALETTE[0x0000];}
		return PALETTE[address & 0x001f];
	}
	
	return 0xff;
}

void PPU_WRITE(uint16_t address, uint8_t data){
	//Pattern table
	if (address <= 0x1fff) {
		//ROM_CHR[address] = data;
		NAMETABLE[address] = data;
	}
	
	//Nametable
	else if (address <= 0x3eff) {
		//NAMETABLE[address & 0x0fff] = data;
		if (MIRRORING == 0x00){						//Vertical mirroring
			//0x2000 = 0x2800, 0x2400 = 0x2c00 ?
			uint16_t offset = ((PPUCTRL & PPUCTRL_NAMETABLE_ADDRESS) * 0x0400) & 0xf7ff;
			NAMETABLE[(address & 0x07ff) + offset] = data;
		} else if (MIRRORING == 0x01){				//Horizontal mirroring
			//0x2000 = 0x2400, 0x2800 = 0x2c00 ?
			uint16_t offset = ((PPUCTRL & PPUCTRL_NAMETABLE_ADDRESS) * 0x0400) & 0x0800;
			NAMETABLE[(address & 0x07ff) + offset] = data;
		}
	}
	
	//Palette $3f00 - $3f1f mirrored until $3fff
	else if (address <= 0x3fff) {
		if (address % 0x04 == 0x00){
			//Is this even right? (originally the if wasnt there. Now it differenciates between foreground and background base color)
			if (address >= 0x10){
				PALETTE[0x10] = data;
			} else {
				PALETTE[0x00] = data;
			}
			PALETTE[0x00] = data;
		}
		PALETTE[address & 0x001f] = data;
	}
}


uint8_t CPU_READ(uint16_t address){
	uint8_t data = 0x00;
	//2KB internal RAM $0000 - $07ff mirrored until $1fff
	if (address <= 0x1fff) {
		data = RAM[address & 0x07ff];
	} 
	
	//NES PPU registers $2000 - $2007 mirrored until $3fff
	else if (address <= 0x3fff) {
		switch(address & 0x0007){
			//PPU_STATUS
			case 0x0002:
				data = PPUSTATUS;
				PPUSTATUS &= ~(PPUSTATUS_VBLANK | 0x80);
				PPU_ADDR_HIGH = 0;
				break;
			//OAM_DATA
			case 0x0004:
				data = OAM[OAMADDR];
				OAMADDR += ((PPUSTATUS & PPUSTATUS_VBLANK) == 0);	//only increment outside of vblank
				break;
		}
	}

	//NES APU and I/O registers $4000 - $401f
	else if (address <= 0x4018) {
		data = RAM[address];
	}
	
	
	//Cartridge space
	else if (address <= 0xffff) {
		if (ROM_PRG_SIZE > 1){
			data = ROM_PRG[address & 0x7fff];
		} else {
			data = ROM_PRG[address & 0x3fff];
		}
	}
	
	//Controller
	if (address == 0x4016){
		data = ControllerStatusGet();
	}

	return data;
}

void CPU_WRITE(uint16_t address, uint8_t data){
	//2KB internal RAM
	if (address <= 0x1fff){
		RAM[address & 0x07ff] = data;
	}
	
	//NES PPU registers
	else if (address <= 0x3fff){
		switch(address & 0x0007){
			//PPU_STATUS
			case 0x0000:
				PPU_TEMP_VRAM_ADDRESS = (PPU_TEMP_VRAM_ADDRESS & 0xf3ff) | ((data & 0x03) << 10);
				PPUCTRL = data;
				break;
			//PPU_MASK
			case 0x0001:
				PPUMASK = data;
				break;
			//OAM_ADDR
			case 0x0003:
				OAMADDR = data;
				break;
			//OAM_DATA
			case 0x0004:
				OAM[OAMADDR] = data;
				OAMADDR++;
				break;
			//PPU_SCROLL
			case 0x0005:
				//https://www.nesdev.org/wiki/PPU_scrolling#The_common_case look at "Summary" for more details
				if (PPU_ADDR_HIGH){
					//PPUSCROLL = (PPUSCROLL & 0xff00) | (uint16_t) data;
					PPU_TEMP_VRAM_ADDRESS = (PPU_TEMP_VRAM_ADDRESS & 0x8c17);
					PPU_TEMP_VRAM_ADDRESS |= (data & 0x07) << 12;
					PPU_TEMP_VRAM_ADDRESS |= (data & 0x38) << 5;
					PPU_TEMP_VRAM_ADDRESS |= (data & 0xc0) << 8;
				} else {
					PPU_FINE_X_SCROLL = data & 0x07;
					PPU_TEMP_VRAM_ADDRESS = (PPU_TEMP_VRAM_ADDRESS & 0xffe0) | (data >> 3);
					//PPUSCROLL = (PPUSCROLL & 0x00ff) | ((data & 0x3f) << 8);
				} 
				PPU_ADDR_HIGH = 1-PPU_ADDR_HIGH;
				break;
			//PPU_ADDR
			case 0x0006:
				if (PPU_ADDR_HIGH){
					PPU_TEMP_VRAM_ADDRESS = (PPU_TEMP_VRAM_ADDRESS & 0xff00) | (uint16_t) data;
					PPUADDR = PPU_TEMP_VRAM_ADDRESS;
				} else {
					PPU_TEMP_VRAM_ADDRESS = (PPU_TEMP_VRAM_ADDRESS & 0x00ff) | ((data & 0x3f) << 8);
				}
				PPU_ADDR_HIGH = 1-PPU_ADDR_HIGH;
				break;
			//PPU_DATA
			case 0x0007:
				PPU_WRITE(PPUADDR, data);
				if ((PPUCTRL & PPUCTRL_VRAM_INCREMENT) == 0x00){
					PPUADDR += 0x01;
				} else  {
					PPUADDR += 0x20;
				}
				break;
		}
	}
	//OAM DMA
	else if (address == 0x4014){
		//This port is located on the CPU. Writing $XX will upload 256 bytes of data from CPU page $XX00-$XXFF to the internal PPU OAM. This page is typically located in internal RAM, commonly $0200-$02FF, but cartridge RAM or ROM can be used as well
		uint16_t copy_address = (data << 8);	//$XX00
		do{
			//OAM[copy_address & 0x00ff] = CPU_READ(copy_address);
			OAM[OAMADDR] = CPU_READ(copy_address);
			OAMADDR++;
			copy_address++;
		} while((copy_address & 0x00ff) != 0x00ff);
	}
	//Controller
	else if (address == 0x4016){
		if (data & 0x01) {
            // Reset the shift register and get the next button state
            CONTROLLER_SHIFT_REGISTER = CONTROLLER_STATE;
            //CONTROLLER_SHIFT_REGISTER |= 0x01;  // Set the status of the first button press
        }
	}
}
