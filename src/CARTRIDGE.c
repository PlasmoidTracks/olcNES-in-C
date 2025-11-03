#include "CARTRIDGE.h"

uint8_t MAPPER = 0x00;
uint8_t* ROM_PRG;
uint8_t* ROM_CHR;

uint8_t ROM_PRG_SIZE;
uint8_t ROM_CHR_SIZE;
uint8_t FLAG_6, FLAG_7, FLAG_8, FLAG_9, FLAG_10;
uint8_t MAPPER;
uint8_t MIRRORING, BATTERY_PACKED_PGR_RAM, TRAINER, IGNORE_MIRRORING_CONTROL;	//FLAG_6
uint8_t VS_UNISYSTEM, PLAYCHOICE_10, NES2_0;	//FLAG_7
uint8_t PGR_RAM_SIZE;	//FLAG_8
uint8_t TV_SYSTEM;		//FLAG_9
uint8_t TV_SYSTEM_EXT, PGR_RAM, BUS_CONFLICTS;	//FLAG_10

void MOUNT(char* path){
	/*
	https://www.nesdev.org/wiki/INES
	iNES
	Header (16 bytes)
    Trainer, if present (0 or 512 bytes)
    PRG ROM data (16384 * x bytes)
    CHR ROM data, if present (8192 * y bytes)
    PlayChoice INST-ROM, if present (0 or 8192 bytes)
    PlayChoice PROM, if present (16 bytes Data, 16 bytes CounterOut) (this is often missing, see PC10 ROM-Images for details)
	*/
	unsigned char buf[1] = {0};
	FILE *ptr;
	ptr = fopen(path, "rb");
	
		//Process Header
	printf("\tHeader: \n");
	//Constants
	for(int i = 0; i < 4; i++){
		fread(buf, 1, 1, ptr);
	}
	fread(buf, 1, 1, ptr);
	ROM_PRG_SIZE = *buf;
	ROM_PRG = malloc(0x4000*ROM_PRG_SIZE);
	printf("ROM_PRG_SIZE: 0x%.2x * 0x4000 \n", *buf);
	fread(buf, 1, 1, ptr);
	ROM_CHR_SIZE = *buf;
	//NAMETABLE = malloc(0x2000*ROM_CHR_SIZE);
	ROM_CHR = malloc(0x2000*ROM_CHR_SIZE);
	printf("ROM_CHR_SIZE: 0x%.2x * 0x2000 \n", *buf);
	
	fread(buf, 1, 1, ptr);
	FLAG_6 = *buf;
	MIRRORING = FLAG_6 & (0x01 << 0);
	printf("MIRRORING: %d\n", MIRRORING);
	BATTERY_PACKED_PGR_RAM = FLAG_6 & (0x01 << 2);
	printf("BATTERY_PACKED_PGR_RAM: %d\n", MIRRORING);
	TRAINER = FLAG_6 & (0x01 << 3);
	IGNORE_MIRRORING_CONTROL = FLAG_6 & (0x01 << 4);
	printf("IGNORE_MIRRORING_CONTROL: %d \n", IGNORE_MIRRORING_CONTROL);
	MAPPER |= (FLAG_6 & 0xf0) >> 4;
	printf("FLAG_6: %.2x \n", *buf);
	
	fread(buf, 1, 1, ptr);
	FLAG_7 = *buf;
	VS_UNISYSTEM = FLAG_7 & (0x01 << 0);
	printf("VS_UNISYSTEM: %d \n", VS_UNISYSTEM);
	PLAYCHOICE_10 = FLAG_7 & (0x01 << 1);
	printf("PLAYCHOICE_10: %d \n", PLAYCHOICE_10);
	NES2_0 = FLAG_7 & (0x03 << 2);
	printf("NES2_0: %d \n", NES2_0);
	MAPPER |= (FLAG_6 & 0xf0);
	printf("MAPPER: %d \n", MAPPER);
	printf("FLAG_7: %.2x \n", *buf);
	
	fread(buf, 1, 1, ptr);
	FLAG_8 = *buf;
	PGR_RAM_SIZE = FLAG_8;
	printf("PGR_RAM_SIZE: %d \n", PGR_RAM_SIZE);
	printf("FLAG_8: %.2x \n", *buf);
	
	fread(buf, 1, 1, ptr);
	FLAG_9 = *buf;
	TV_SYSTEM = FLAG_9 & 0x01;
	printf("TV_SYSTEM: %d \n", TV_SYSTEM);
	printf("FLAG_9: %.2x \n", *buf);
	
	fread(buf, 1, 1, ptr);
	FLAG_10 = *buf;
	TV_SYSTEM_EXT = FLAG_10 & 0x03;
	printf("TV_SYSTEM_EXT: %d \n", TV_SYSTEM_EXT);
	PGR_RAM = FLAG_10 & (0x01 << 4);
	printf("PGR_RAM: %d \n", PGR_RAM);
	BUS_CONFLICTS = FLAG_10 & (0x01 << 5);
	printf("BUS_CONFLICTS: %d \n", BUS_CONFLICTS);
	printf("FLAG_10: %.2x \n", *buf);
	
	//unused padding
	for(int i = 0; i < 5; i++){
		fread(buf, 1, 1, ptr);
	}
	
		//Process Trainer
	printf("\tTrainer\n");
	if (TRAINER){
		for(int i = 0; i < 512; i++){
			fread(buf, 1, 1, ptr);
			printf("%.2x \n", *buf);
		}
	} else {
		printf("No trainer\n");
	}
	
		//Process PGR ROM
	printf("\tProgram ROM\n");
	printf("PGR ROM: 0x%.4x\n", ROM_PRG_SIZE*0x4000);
	for(int i = 0; i < ROM_PRG_SIZE*0x4000; i++){
		fread(buf, 1, 1, ptr);
		ROM_PRG[i] = *buf;
	}
	
	
		//Process CHR ROM
	printf("\tCharacter ROM\n");
	printf("CHR ROM: 0x%.4x\n", ROM_CHR_SIZE*0x2000);
	for(int i = 0; i < ROM_CHR_SIZE*0x2000; i++){
		fread(buf, 1, 1, ptr);
		//NAMETABLE[i] = *buf;
		ROM_CHR[i] = *buf;
	}
	
		//Process PlayChoice
	//ignored
	
	return;
}

void DUMP_ROM(){
	for(int i = 0; i < ROM_PRG_SIZE*0x0010 / 8; i++){
		for(int j = 0; j < 8; j++){
			printf("%.2x ", ROM_PRG[i*8+j]);
		}
		printf("\n");
	}
}
