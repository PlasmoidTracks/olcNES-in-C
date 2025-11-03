#include "raylib.h"
#include "NES.h"
#include "CONTROLLER.h"
#include <stdint.h>
#include <time.h>

#define EMULATOR_BGC (Color) { 0, 0, 32 }

#define DEBUG_DISPLAY 1

char 		buffer[255];
Vector2 	pos;
int 		Emulator_run = 0;
//uint8_t 	debug_palette = 0;
uint8_t 	current_palette = 0;
uint8_t 	debug_coarse_x = 0;
uint8_t 	debug_coarse_y = 0;
int tmp = 0;

void DrawTileByID(uint8_t ID, int x, int y, int scale, int patterntableID){
	for(int py = 0; py < 8; py++){
		//16 bits-per-tile, 1 tile = 8x8 pixels
		uint8_t tx = (ID & 0x0f);
		uint8_t ty = (ID & 0xf0) >> 4;
		uint8_t value_p1 = PPU_READ((0 + py + 0x0010*tx + 0x0100*ty) | (patterntableID << 12)); 
		uint8_t value_p2 = PPU_READ((8 + py + 0x0010*tx + 0x0100*ty) | (patterntableID << 12)); 
		
		uint8_t sub_palette_id;
		uint8_t color_id;
		Color c;
		
		for(int i = 0; i < 8; i++){
			if (i == 0){sub_palette_id = (  (value_p1 & 0x01) 			   | ((value_p2 & 0x01) << 1) );} 
			else 	   {sub_palette_id = ( ((value_p1 & (0x01 << i)) >> i) | ((value_p2 & (0x01 << i)) >> (i-1)) );}
			color_id = PPU_READ(0x3f00 + (current_palette*4) + sub_palette_id);
			//color_id = PPU_READ(0x3f00 + (current_palette*4) + (rand()%4)); //DEBUG
			c = (Color){PPU_RGB[color_id][0], PPU_RGB[color_id][1], PPU_RGB[color_id][2], 255};
			DrawRectangle(x + scale * (7-i), y + py*scale, scale, scale, c);
		}
	}
}


int main(){
	time_t t;
	srand((unsigned) time(&t));
	//MOUNT("roms/pacman.nes");
	MOUNT("roms/pacman.nes");
	RESET();
	
    const int screenWidth = 1440, screenHeight = 960;
    InitWindow(screenWidth, screenHeight, "NES Emulator");
    SetTargetFPS(60);
	Font ft_debug = LoadFont("fonts/MozartNbp-93Ey.ttf");
	
	//Entering main loop
    while (!WindowShouldClose())
    {
			//USER CONTROL
		//run Emulator or not
		if (IsKeyPressed(KEY_SPACE)){
			Emulator_run = !Emulator_run;
		}
		
		//Manual clocking
		if (IsKeyPressed(KEY_ENTER) || IsKeyDown(KEY_BACKSPACE)){
			if (IsKeyDown(KEY_RIGHT_SHIFT) || IsKeyDown(KEY_LEFT_SHIFT)){
				for(int i = 0; i < 128; i++){
					NES_CLOCK();
					NES_CLOCK();
					do{ NES_CLOCK(); } while( EXECUTION_CYCLES > 0 );
				}
			} else {
				NES_CLOCK();
				NES_CLOCK();
				do{ NES_CLOCK(); } while( EXECUTION_CYCLES > 0 );
			}
		}
		
		//other
		/*if (IsKeyPressed(KEY_P)){
			debug_palette = (debug_palette+1)&0x07;
		}*/
		
		//Interrupts
		if (IsKeyPressed(KEY_R)){
			CPU_RES();
		}
		if (IsKeyPressed(KEY_I)){
			CPU_IRQ();
		}
		if (IsKeyPressed(KEY_N)){
			CPU_NMI();
		}
		
		if (IsKeyDown(KEY_X)){
			debug_coarse_x = (debug_coarse_x+1)&0x3f;
		}
		if (IsKeyDown(KEY_Z)){
			debug_coarse_y = (debug_coarse_y+1)&0x3f;
		}
		
		//Player emulator control
		
		
			//DRAWING
        BeginDrawing();
            ClearBackground(EMULATOR_BGC);
			
			//Draw display DEBUG
			if(DEBUG_DISPLAY){
				for(int y = 0; y < 30; y++){
					for(int x = 0; x < 32; x++){
						uint8_t corner = ((x>>1)&0x01) | (((y>>1)&0x01)<<1);
						uint8_t attribute = PPU_READ(0x23c0 + ((x)>>2)+8*((y)>>2));
						//printf("attribute %x corner at %d, %d - %d\n", ((x)>>2)+8*((y)>>2), x, y, corner);
						current_palette = (attribute >> (2*corner)) & 0x03;
						DrawTileByID(PPU_READ(0x2000 + x + y*0x20 + debug_coarse_x + debug_coarse_y*0x20), 32*x, 32*y, 4, 0);
					}
				}
			}
			//CloseWindow();
			

			//Run Emulator
			ControllerStatusUpdate();
			clock_t t = clock();
			int ticks = 0;
			if (Emulator_run){
				while((!FRAME_COMPLETE && !IsKeyDown(KEY_Q)) || (IsKeyDown(KEY_Q) && (double)(clock()-t)/CLOCKS_PER_SEC < 1/120.0)){
					NES_CLOCK();
					ticks++;
				}
				FRAME_COMPLETE = 0;
			}
			
			
			
			//Draw CHR-ROM
			uint8_t value_p1;
			uint8_t value_p2;
			int posY;
			int posX;
			uint8_t color_id;
			uint8_t palette_id;
			Color c;
			int vramScale = 1;
			for(int ty = 0; ty < 16; ty++){
				for(int tx = 0; tx < 16; tx++){
					for(int py = 0; py < 8; py++){
						//Background
						posX = screenWidth-256;
						posY = screenHeight-vramScale*128 + vramScale * (8*ty + py) - 320;
						
						//16 bits-per-tile, 1 tile = 8x8 pixels
						value_p1 = PPU_READ(0 + py + 16*tx + 256*ty);
						value_p2 = PPU_READ(8 + py + 16*tx + 256*ty);
						
						for(int i = 0; i < 8; i++){
							if (i == 0){palette_id = (  (value_p1 & 0x01) 			   | ((value_p2 & 0x01) << 1) );} 
							else 	   {palette_id = ( ((value_p1 & (0x01 << i)) >> i) | ((value_p2 & (0x01 << i)) >> (i-1)) );}
							color_id = PPU_READ(0x3f00 + (current_palette*4) + palette_id);
							c = (Color){PPU_RGB[color_id][0], PPU_RGB[color_id][1], PPU_RGB[color_id][2], 255};
							DrawRectangle(posX + vramScale * (8*tx + 7-i), posY, vramScale, vramScale, c);
						}
						
						value_p1 = PPU_READ(0x1000 + py + 16*tx + 256*ty);
						value_p2 = PPU_READ(0x1008 + py + 16*tx + 256*ty);
						
						for(int i = 0; i < 8; i++){
							if (i == 0){palette_id = (  (value_p1 & 0x01) 			   | ((value_p2 & 0x01) << 1) );} 
							else 	   {palette_id = ( ((value_p1 & (0x01 << i)) >> i) | ((value_p2 & (0x01 << i)) >> (i-1)) );}
							color_id = PPU_READ(0x3f00 + (current_palette*4) + palette_id);
							c = (Color){PPU_RGB[color_id][0], PPU_RGB[color_id][1], PPU_RGB[color_id][2], 255};
							DrawRectangle(posX + vramScale * (128 + 8*tx + 7-i), posY, vramScale, vramScale, c);
						}
					}
				}
			}
			
			//Draw palette
			for(int i = 0; i <= 0x1f; i ++){
				Color c = (Color){PPU_RGB[PPU_READ(0x3f00 | i)][0], PPU_RGB[PPU_READ(0x3f00 | i)][1], PPU_RGB[PPU_READ(0x3f00 | i)][2], 255};
				DrawRectangle(screenWidth-400 + i*8 + 16*(i>>2) + 24*(i>>4), screenHeight-320, 8, 8, c);
			}
			
			//Show ZeroPage
			for(int y = 0; y < 16; y++){
				for(int x = 0; x < 16; x++){
					sprintf(buffer, "%.2x", CPU_READ(y*16+x));
					pos.x = screenWidth-384+x*24; pos.y = screenHeight-288+y*18;
					DrawTextEx(ft_debug, buffer, pos, 20, 1, YELLOW);
				}
			}
			
			//Show CPU Status
				//A:$00 X:$00 Y:$00
			sprintf(buffer, "A:$%.2x X:$%.2x Y:$%.2x", A, X, Y);
			pos.x = screenWidth-256; pos.y = 8;
			DrawTextEx(ft_debug, buffer, pos, 20, 1, YELLOW);
				//PC:$0000 SP:$01ff
			sprintf(buffer, "PC:$%.4x SP:$%.4x", PC, SP);
			pos.x = screenWidth-256; pos.y = 28;
			DrawTextEx(ft_debug, buffer, pos, 20, 1, YELLOW);
				//C0 Z0 I0 D0 50 B0 V0 N0
			sprintf(buffer, "C%.1x Z%.1x I%.1x D%.1x 5%.1x B%.1x V%.1x N%.1x", FLAG_GET(FLAG_C), FLAG_GET(FLAG_Z), FLAG_GET(FLAG_I), FLAG_GET(FLAG_D), FLAG_GET(FLAG_5), FLAG_GET(FLAG_B), FLAG_GET(FLAG_V), FLAG_GET(FLAG_N)); 
			pos.x = screenWidth-256; pos.y = 48;
			DrawTextEx(ft_debug, buffer, pos, 20, 1, YELLOW);
				//CYC: 0000000000
			sprintf(buffer, "CYC:%.12ld", CPU_CYCLE);
			pos.x = screenWidth-256; pos.y = 68;
			DrawTextEx(ft_debug, buffer, pos, 20, 1, YELLOW);
			
			//Show Disassembly
			uint16_t addr = PC;
			for(int i = 0; i < 8; i++){
				ASM_DISASSEMBLE(addr, buffer);
				pos.x = screenWidth-256; pos.y = 88+i*20;
				DrawTextEx(ft_debug, buffer, pos, 20, 1, YELLOW);
				addr += INSTRUCTION_BYTES[INSTRUCTION_ADDRESS_MODE[CPU_READ(addr)]];
			}
			
			//Show PPU Registers
			sprintf(buffer, "CTRL:$%.2x MASK:$%.2x STAT:$%.2x", PPUCTRL, PPUMASK, PPUSTATUS);
			pos.x = screenWidth-256; pos.y = 272;
			DrawTextEx(ft_debug, buffer, pos, 20, 1, YELLOW);
			
			sprintf(buffer, "ADDR:$%.4x", PPUADDR);//, CPU_READ(0x2007));
			pos.x = screenWidth-256; pos.y = 292;
			DrawTextEx(ft_debug, buffer, pos, 20, 1, YELLOW);
			
			sprintf(buffer, "SCRLX:$%.1x OAMD:$%.2x", PPU_FINE_X_SCROLL, OAMDATA);
			pos.x = screenWidth-256; pos.y = 312;
			DrawTextEx(ft_debug, buffer, pos, 20, 1, YELLOW);
			
			sprintf(buffer, "OAMA:$%.2x OAMDMA:$%.2x", OAMADDR, OAMDMA);
			pos.x = screenWidth-256; pos.y = 332;
			DrawTextEx(ft_debug, buffer, pos, 20, 1, YELLOW);
			

			//Show Controller inputs
			sprintf(buffer, "JOY1:$%.2x", CONTROLLER_STATE);
			pos.x = screenWidth-256; pos.y = 364;
			DrawTextEx(ft_debug, buffer, pos, 20, 1, YELLOW);

			sprintf(buffer, "JOY2:$%.2x", CONTROLLER_STATE);
			pos.x = screenWidth-256; pos.y = 384;
			DrawTextEx(ft_debug, buffer, pos, 20, 1, YELLOW);


			//show ticks/frame
			sprintf(buffer, "ticks/frame: %d", ticks);
			pos.x = screenWidth-256; pos.y = 416;
			DrawTextEx(ft_debug, buffer, pos, 20, 1, YELLOW);

			
			DrawFPS(screenWidth-80, 8);
			
        EndDrawing();
    }

    CloseWindow();
	
	return 0;
}