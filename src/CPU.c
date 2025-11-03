#include "CPU.h"

uint8_t A = 0x00;
uint8_t X = 0x00;
uint8_t Y = 0x00;
uint16_t PC = 0x0000;
uint16_t PREV_PC = 0x0000;
uint8_t SP = 0xff; // + 0x0100
uint8_t F = 0x00;
long CPU_CYCLE = 0;
uint8_t EXECUTION_CYCLES = 0;

uint16_t NMI = 0xfffa;
uint16_t RES = 0xfffc;
uint16_t IRQ = 0xfffe;


void PUSH(uint8_t data){
	CPU_WRITE(0x0100|SP, data);
	SP--;
}

uint8_t PULL(){
	SP++;
	return CPU_READ(0x0100|SP);
}

const char* ADDRESS_MODES_NAME[14] = 
{
	"ABS", 
	"ABS_X", 
	"ABS_Y", 
	"IMM", 
	"IND", 
	"X_IND", 
	"IND_Y", 
	"REL", 
	"ZPG", 
	"ZPG_X", 
	"ZPG_Y", 
	"ACC", 
	"IMPL", 
	"NON", 
};

uint8_t INSTRUCTION_BYTES[14] = { 3, 3, 3, 2, 3, 2, 2, 2, 2, 2, 2, 1, 1, 1, };

const char* OPCODE_NAME[77] = 
{
	"ORA",    // ACC := ACC | [address]
    "AND",    // ACC := ACC & [address]
    "EOR",    // ACC := ACC ^ [address]
    "ADC",    // ACC := ACC + [address]
    "SBC",    // ACC := ACC - [address]
    "CMP",    // ACC - [address]
    "CPX",    // X - [address]
    "CPY",    // Y - [address]
    "DEC",    // [address] := [address]-1
    "DEX",    // X := X-1
    "DEY",    // Y := Y-1
    "INC",    // [address] := [address]+1
    "INX",    // X := X+1
    "INY",    // Y := Y+1
    "ASL",    // [address] := [address] << 1
    "ROL",    // [address] := ([address] << 1) + FLAG.C
    "LSR",    // [address] := [address] >> 1
    "ROR",    // [address] := ([address] >> 1) + (FLAG.C << 7)
    
    // Move commands
    "LDA",    // ACC := [address]
    "STA",    // [address] := ACC
    "LDX",    // X := [address]
    "STX",    // [address] := X
    "LDY",    // Y := [address]
    "STY",    // [address] := Y
    "TAX",    // X := ACC
    "TXA",    // ACC := X
    "TAY",    // Y := ACC
    "TYA",    // ACC := Y
    "TSX",    // X := [SP]
    "TXS",    // [SP] := X
    "PLA",    // SP++, ACC := [SP]        //Pull to acc
    "PHA",    // [SP] := ACC, SP--;       //Push from acc
    "PLP",    // SP++, SR := [SP]         //Pull to status-register
    "PHP",    // [SP] := SR, SP--;        //push from status-register
    
    // Jump/Flag commands
    "BPL",    // branch on N=0
    "BMI",    // branch on N=1
    "BVC",    // branch on V=0
    "BVS",    // branch on V=1
    "BCC",    // branch on C=0
    "BCS",    // branch on C=1
    "BNE",    // branch on Z=0
    "BEQ",    // branch on Z=1
    "BRK",    // [SP] := PC, SP--, [SP] := SR, PC := $FFFE
    "RTI",    // SR := [SP], SP++, PC := [SP]
    "JSR",    // [SP] := PC, SR--, PC := [address]
    "RTS",    // SP++, PC := [SP]
    "JMP",    // PC := [address]      //or PC := address???
    "BIT",    // FLAG.N := b7, FLAG.V := b6, FLAG.Z := ACC & [address]
    "CLC",    // FLAG.C := 0
    "SEC",    // FLAG.C := 1
    "CLD",    // FLAG.D := 0
    "SED",    // FLAG.D := 1
    "CLI",    // FLAG.I := 0
    "SEI",    // FLAG.I := 1
    "CLV",    // FLAG.V := 0
    "NOP",    // does nothing, but also catches all illegal instructions
    
	//Illegal Opcodes
	"ALR", 
	"ANC", 
	"ANE", 
	"ARR", 
	"DCP", 
	"ISC", 
	"LAS", 
	"LAX", 
	"LXA", 
	"RLA", 
	"RRA", 
	"SAX", 
	"SBX", 
	"SHA", 
	"SHX", 
	"SHY", 
	"SLO", 
	"SRE", 
	"TAS", 
	"USBC", 
	"JAM"
};

uint8_t INSTRUCTION_OPCODE[0x100] = 
{
	//0		1		2		3		4		5		6		7		8		9		a		b 		c 		d 		e 		f
	BRK, 	ORA, 	JAM, 	SLO, 	NOP, 	ORA, 	ASL, 	SLO, 	PHP, 	ORA, 	ASL, 	ANC, 	NOP, 	ORA, 	ASL, 	SLO, 
	BPL, 	ORA, 	JAM, 	SLO, 	NOP, 	ORA, 	ASL, 	SLO, 	CLC, 	ORA, 	NOP, 	SLO, 	NOP, 	ORA, 	ASL, 	SLO, 
	JSR, 	AND, 	JAM, 	RLA, 	BIT, 	AND, 	ROL, 	RLA, 	PLP, 	AND, 	ROL, 	ANC, 	BIT, 	AND, 	ROL, 	RLA, 
	BMI, 	AND, 	JAM, 	RLA, 	NOP, 	AND, 	ROL, 	RLA, 	SEC, 	AND, 	NOP, 	RLA, 	NOP, 	AND, 	ROL, 	RLA, 
	RTI, 	EOR, 	JAM, 	SRE, 	NOP, 	EOR, 	LSR, 	SRE, 	PHA, 	EOR, 	LSR, 	ALR, 	JMP, 	EOR, 	LSR, 	SRE, 
	BVC, 	EOR, 	JAM, 	SRE, 	NOP, 	EOR, 	LSR, 	SRE, 	CLI, 	EOR, 	NOP, 	SRE, 	NOP, 	EOR, 	LSR, 	SRE, 
	RTS, 	ADC, 	JAM, 	RRA, 	NOP, 	ADC, 	ROR, 	RRA, 	PLA, 	ADC, 	ROR, 	ARR, 	JMP, 	ADC, 	ROR, 	RRA, 
	BVS, 	ADC, 	JAM, 	RRA, 	NOP, 	ADC, 	ROR, 	RRA, 	SEI, 	ADC, 	NOP, 	RRA,  	NOP, 	ADC, 	ROR, 	RRA, 

	NOP, 	STA, 	NOP, 	SAX, 	STY, 	STA, 	STX, 	SAX, 	DEY, 	NOP, 	TXA, 	ANE, 	STY, 	STA, 	STX, 	SAX, 
	BCC, 	STA, 	JAM, 	SHA, 	STY, 	STA, 	STX, 	SAX, 	TYA, 	STA, 	TXS, 	TAS, 	SHY, 	STA, 	SHX, 	SHA, 
	LDY, 	LDA, 	LDX, 	LAX, 	LDY, 	LDA, 	LDX, 	LAX, 	TAY, 	LDA, 	TAX, 	LXA, 	LDY, 	LDA, 	LDX, 	LAX, 
	BCS, 	LDA, 	JAM, 	LAX, 	LDY, 	LDA, 	LDX, 	LAX, 	CLV, 	LDA, 	TSX, 	LAS, 	LDY, 	LDA, 	LDX, 	LAX, 
	CPY, 	CMP, 	NOP, 	DCP, 	CPY, 	CMP, 	DEC, 	DCP, 	INY, 	CMP, 	DEX, 	SBX, 	CPY, 	CMP, 	DEC, 	DCP, 
	BNE, 	CMP, 	JAM, 	DCP, 	NOP, 	CMP, 	DEC, 	DCP, 	CLD, 	CMP, 	NOP, 	DCP, 	NOP, 	CMP, 	DEC, 	DCP, 
	CPX, 	SBC, 	NOP, 	ISC, 	CPX, 	SBC, 	INC, 	ISC, 	INX, 	SBC, 	NOP, 	USBC,	CPX, 	SBC, 	INC, 	ISC, 
	BEQ, 	SBC, 	JAM, 	ISC, 	NOP, 	SBC, 	INC, 	ISC, 	SED, 	SBC, 	NOP, 	ISC, 	NOP, 	SBC, 	INC, 	ISC, 
};

uint8_t INSTRUCTION_ADDRESS_MODE[0x100] = 
{
	//0		1		2		3		4		5		6		7		8		9		a		b 		c 		d 		e 		f
	IMPL, 	X_IND, 	NON, 	X_IND, 	ZPG, 	ZPG, 	ZPG, 	ZPG, 	IMPL, 	IMM, 	ACC, 	IMM, 	ABS, 	ABS, 	ABS, 	ABS, 
	REL, 	IND_Y, 	NON, 	IND_Y, 	ZPG_X, 	ZPG_X, 	ZPG_X, 	ZPG_X, 	IMPL, 	ABS_Y, 	IMPL, 	ABS_Y, 	ABS_X, 	ABS_X, 	ABS_X, 	ABS_X, 
	ABS, 	X_IND, 	NON, 	X_IND, 	ZPG, 	ZPG, 	ZPG, 	ZPG, 	IMPL, 	IMM, 	ACC, 	IMM, 	ABS, 	ABS, 	ABS, 	ABS, 
	REL, 	IND_Y, 	NON, 	IND_Y, 	ZPG_X, 	ZPG_X, 	ZPG_X, 	ZPG_X, 	IMPL, 	ABS_Y, 	IMPL, 	ABS_Y, 	ABS_X, 	ABS_X, 	ABS_X, 	ABS_X, 
	IMPL, 	X_IND, 	NON, 	X_IND, 	ZPG, 	ZPG, 	ZPG, 	ZPG, 	IMPL, 	IMM, 	ACC, 	IMM, 	ABS, 	ABS, 	ABS, 	ABS, 
	REL, 	IND_Y, 	NON, 	IND_Y, 	ZPG_X, 	ZPG_X, 	ZPG_X, 	ZPG_X, 	IMPL, 	ABS_Y, 	IMPL, 	ABS_Y, 	ABS_X, 	ABS_X, 	ABS_X, 	ABS_X, 
	IMPL, 	X_IND, 	NON, 	X_IND, 	ZPG, 	ZPG, 	ZPG, 	ZPG, 	IMPL, 	IMM, 	ACC, 	IMM, 	IND, 	ABS, 	ABS, 	ABS, 
	REL, 	IND_Y, 	NON, 	IND_Y, 	ZPG_X, 	ZPG_X, 	ZPG_X, 	ZPG_X, 	IMPL, 	ABS_Y, 	IMPL, 	ABS_Y, 	ABS_X, 	ABS_X, 	ABS_X, 	ABS_X, 

	IMM, 	X_IND, 	IMM, 	X_IND, 	ZPG, 	ZPG, 	ZPG, 	ZPG, 	IMPL, 	IMM, 	IMPL, 	IMM, 	ABS, 	ABS, 	ABS, 	ABS, 
	REL, 	IND_Y, 	NON, 	IND_Y, 	ZPG_X, 	ZPG_X, 	ZPG_Y, 	ZPG_Y, 	IMPL, 	ABS_Y, 	IMPL, 	ABS_Y, 	ABS_X, 	ABS_X, 	ABS_Y, 	ABS_Y, 
	IMM, 	X_IND, 	IMM, 	X_IND, 	ZPG, 	ZPG, 	ZPG, 	ZPG, 	IMPL, 	IMM, 	IMPL, 	IMM, 	ABS, 	ABS, 	ABS, 	ABS, 
	REL, 	IND_Y, 	NON, 	IND_Y, 	ZPG_X, 	ZPG_X, 	ZPG_Y, 	ZPG_Y, 	IMPL, 	ABS_Y, 	IMPL, 	ABS_Y, 	ABS_X, 	ABS_X, 	ABS_Y, 	ABS_Y, 
	IMM, 	X_IND, 	IMM, 	X_IND, 	ZPG, 	ZPG, 	ZPG, 	ZPG, 	IMPL, 	IMM, 	IMPL, 	IMM, 	ABS, 	ABS, 	ABS, 	ABS, 
	REL, 	IND_Y, 	NON, 	IND_Y, 	ZPG_X, 	ZPG_X, 	ZPG_X, 	ZPG_X, 	IMPL, 	ABS_Y, 	IMPL, 	ABS_Y, 	ABS_X, 	ABS_X, 	ABS_X, 	ABS_X, 
	IMM, 	X_IND, 	IMM, 	X_IND, 	ZPG, 	ZPG, 	ZPG, 	ZPG, 	IMPL, 	IMM, 	IMPL, 	IMM, 	ABS, 	ABS, 	ABS, 	ABS, 
	REL, 	IND_Y, 	NON, 	IND_Y, 	ZPG_X, 	ZPG_X, 	ZPG_X, 	ZPG_X, 	IMPL, 	ABS_Y, 	IMPL, 	ABS_Y, 	ABS_X, 	ABS_X, 	ABS_X, 	ABS_X, 
};

uint8_t INSTRUCTION_CYCLES[0x100] = 
{
	//0		1		2		3		4		5		6		7		8		9		a		b 		c 		d 		e 		f
	7, 		6,		1,		8,		3,		3,		5,		5,		3,		2,		2,		2,		4,		4,		6,		6,
	2,		5,		1,		8,		4,		4,		6,		6,		2,		4,		2,		7,		4,		4,		7,		7,
	6, 		6,		1,		8,		3,		3,		5,		5,		4,		2,		2,		2,		4,		4,		6,		6,
	2,		5,		1,		8,		4,		4,		6,		6,		2,		4,		2,		7,		4,		4,		7,		7,
	6, 		6,		1,		8,		3,		3,		5,		5,		3,		2,		2,		2,		3,		4,		6,		6,
	2,		5,		1,		8,		4,		4,		6,		6,		2,		4,		2,		7,		4,		4,		7,		7,
	6, 		6,		1,		8,		3,		3,		5,		5,		4,		2,		2,		2,		5,		4,		6,		6,
	2,		5,		1,		8,		4,		4,		6,		6,		2,		4,		2,		7,		4,		4,		7,		7,
	
	2, 		6,		2,		6,		3,		3,		3,		3,		2,		2,		2,		2,		4,		4,		4,		4,
	2,		6,		1,		6,		4,		4,		4,		4,		2,		5,		2,		5,		5,		5,		5,		5,
	2, 		6,		2,		6,		3,		3,		3,		3,		2,		2,		2,		2,		4,		4,		4,		4,
	2, 		5,		1,		5,		4,		4,		4,		4,		2,		4,		2,		4,		4,		4,		4,		4,
	2, 		6,		2,		8,		3,		3,		5,		5,		2,		2,		2,		2,		4,		4,		6,		6,
	2, 		5,		1,		8,		4,		4,		6,		6,		2,		4,		2,		7,		4,		4,		7,		7,
	2, 		6,		2,		8,		3,		3,		5,		5,		2,		2,		2,		2,		4,		4,		6,		6,
	2, 		5,		1,		8,		4,		4,		6,		6,		2,		4,		2,		7,		4,		4,		7,		7,
};

uint8_t INSTRUCTION_EXTRA_CYCLES_PAGE_BOUNDARY[0x100] = 
{
	//0		1		2		3		4		5		6		7		8		9		a		b 		c 		d 		e 		f
	0, 		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,
	0,		1,		0,		0,		0,		0,		0,		0,		0,		1,		0,		0,		1,		1,		0,		0,
	0, 		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,
	0,		1,		0,		0,		0,		0,		0,		0,		0,		1,		0,		0,		1,		1,		0,		0,
	0, 		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,
	0,		1,		0,		0,		0,		0,		0,		0,		0,		1,		0,		0,		1,		1,		0,		0,
	0, 		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,
	0,		1,		0,		0,		0,		0,		0,		0,		0,		1,		0,		0,		1,		1,		0,		0,
	
	0, 		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,
	0, 		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,
	0, 		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,
	0, 		1,		0,		1,		0,		0,		0,		0,		0,		1,		0,		1,		1,		1,		1,		1,
	0, 		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,
	0, 		1,		0,		0,		0,		0,		0,		0,		0,		1,		0,		0,		1,		1,		0,		0,
	0, 		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,		0,
	0, 		1,		0,		0,		0,		0,		0,		0,		0,		1,		0,		0,		1,		1,		0,		0,
};

void INSTRUCTION_PRINT(uint8_t instruction){
	printf("0x%.2x - %s %s\n", instruction, OPCODE_NAME[INSTRUCTION_OPCODE[instruction]], ADDRESS_MODES_NAME[INSTRUCTION_ADDRESS_MODE[instruction]]);
}

uint8_t FLAG_C = 0x01, FLAG_Z = 0x02, FLAG_I = 0x04, FLAG_D = 0x08, FLAG_B = 0x10, FLAG_5 = 0x20, FLAG_V = 0x40, FLAG_N = 0x80;

uint8_t FLAG_GET(uint8_t flag){
	return (F & flag)!=0;
}

void FLAG_SET(uint8_t flag, uint16_t value){
	F = (F & ~flag) | ((value!=0)*flag);
}


void CPU_RES(){
	A = 0x00;
	X = 0x00;
	Y = 0x00;
	PC = 0x0000;
	SP = 0xfd;
	F = 0x00 | FLAG_5;
	
	PC = CPU_READ(RES) | (CPU_READ(RES+1) << 8);
	
	CPU_CYCLE = 0;
}

void CPU_IRQ(){
	if (FLAG_GET(FLAG_I)){
		PUSH(PC >> 8);
		PUSH(PC & 0xff);
		
		FLAG_SET(FLAG_B, 0);
		FLAG_SET(FLAG_5, 1);
		FLAG_SET(FLAG_I, 1);
		PUSH(F);
		
		PC = CPU_READ(IRQ) | (CPU_READ(IRQ+1) << 8);
		
		EXECUTION_CYCLES = 7;
	}
}

void CPU_NMI(){
	PUSH(PC >> 8);
	PUSH(PC & 0xff);
	
	FLAG_SET(FLAG_B, 0);
	FLAG_SET(FLAG_5, 1);
	FLAG_SET(FLAG_I, 1);
	PUSH(F);
	
	PC = CPU_READ(NMI) | (CPU_READ(NMI+1) << 8);
	
	EXECUTION_CYCLES = 7;
}


uint8_t ASM_DISASSEMBLE_EXT(uint16_t address){
	uint8_t size = 1;
	uint8_t value = CPU_READ(address);
	uint8_t adm = INSTRUCTION_ADDRESS_MODE[value];
	uint8_t bytes = INSTRUCTION_BYTES[adm];
	uint16_t tmp;
	//printf("0x%.4x - [$%.2x] %d: %s %s ", address, value, bytes, OPCODE_NAME[INSTRUCTION_OPCODE[value]], ADDRESS_MODES_NAME[INSTRUCTION_ADDRESS_MODE[value]]);
	printf("[$%.4x]: %s %s ", address, OPCODE_NAME[INSTRUCTION_OPCODE[value]], ADDRESS_MODES_NAME[INSTRUCTION_ADDRESS_MODE[value]]);
	switch(bytes){
		case 1:
			printf("\n");
			break;
		case 2:
			switch(adm){
				case X_IND:
					printf("[$%.4x] <- [[$%.4x + X$%.2x] [$%.4x + X$%.2x]]]\n", CPU_READ(CPU_READ(address+1) + X) | (CPU_READ(CPU_READ(address+1) + X + 1)<<8), CPU_READ(address+1), X, CPU_READ(address+1)+1, X);
					break;
				case REL:
					printf("[$%.4x + $%.2x - $%.2x]\n", address+2, (CPU_READ(address+1) & 0x7f), (CPU_READ(address+1) & 0x80));
					break;
				case ZPG_X:
					printf("[$00%.2x + X$%.2x & 0x00ff]\n", CPU_READ(address+1), X);
					break;
				case ZPG_Y:
					printf("[$00%.2x + Y$%.2x & 0x00ff]\n", CPU_READ(address+1), Y);
					break;
				case IND_Y:
					printf("[$%.4x + Y$%.2x] <- [[$%.2x] [$%.2x]]\n", ((CPU_READ((uint8_t)(CPU_READ(address+1) + 1)) << 8) | CPU_READ(CPU_READ(address+1))), Y, (uint8_t)(CPU_READ(address+1) + 1), CPU_READ(address+1));
					break;
				default:
					printf("[$%.2x]\n", CPU_READ(address+1));
					break;
			}
			size ++;
			break;
		case 3:
			switch(adm){
				case ABS_X:
					printf("[$%.4x + $%.2x]\n", (CPU_READ(address+2)<<8) | CPU_READ(address+1), X);
					break;
				case ABS_Y:
					printf("[$%.4x + $%.2x]\n", (CPU_READ(address+2)<<8) | CPU_READ(address+1), Y);
					break;
				case IND:
					tmp = CPU_READ(address+1) | (CPU_READ(address+2)<<8);
					printf("[$%.4x] <- [[$%.4x] [$%.4x]]\n", (CPU_READ((tmp & 0xff00) | ((tmp+1) & 0x00ff))<<8) | (CPU_READ(tmp)), (tmp & 0xff00) | ((tmp+1) & 0x00ff), tmp);
					break;
				default:
					printf("[$%.4x]\n", (CPU_READ(address+2)<<8) | CPU_READ(address+1));
					break;
			}
			size += 2;
			break;
	}
	return size;
}

uint8_t ASM_DISASSEMBLE(uint16_t address, char* buffer){
	uint8_t size = 1;
	uint8_t value = CPU_READ(address);
	uint8_t adm = INSTRUCTION_ADDRESS_MODE[value];
	uint8_t bytes = INSTRUCTION_BYTES[adm];
	uint16_t tmp;
	//printf("0x%.4x - [$%.2x] %d: %s %s ", address, value, bytes, OPCODE_NAME[INSTRUCTION_OPCODE[value]], ADDRESS_MODES_NAME[INSTRUCTION_ADDRESS_MODE[value]]);
	//sprintf(buffer, "[$%.4x]: %s %s ", address, OPCODE_NAME[INSTRUCTION_OPCODE[value]], ADDRESS_MODES_NAME[INSTRUCTION_ADDRESS_MODE[value]]);
	switch(bytes){
		case 1:
			sprintf(buffer, "[$%.4x]: %s %s\n", address, OPCODE_NAME[INSTRUCTION_OPCODE[value]], ADDRESS_MODES_NAME[INSTRUCTION_ADDRESS_MODE[value]]);
			break;
		case 2:
			switch(adm){
				case X_IND:
					sprintf(buffer, "[$%.4x]: %s %s [$%.4x]\n", address, OPCODE_NAME[INSTRUCTION_OPCODE[value]], ADDRESS_MODES_NAME[INSTRUCTION_ADDRESS_MODE[value]], CPU_READ(CPU_READ(address+1) + X) | (CPU_READ(CPU_READ(address+1) + X + 1)<<8));
					break;
				case REL:
					sprintf(buffer, "[$%.4x]: %s %s [$%.4x]\n", address, OPCODE_NAME[INSTRUCTION_OPCODE[value]], ADDRESS_MODES_NAME[INSTRUCTION_ADDRESS_MODE[value]], address+2 + (CPU_READ(address+1) & 0x7f) - (CPU_READ(address+1) & 0x80));
					break;
				case ZPG_X:
					sprintf(buffer, "[$%.4x]: %s %s [$00%.2x]\n", address, OPCODE_NAME[INSTRUCTION_OPCODE[value]], ADDRESS_MODES_NAME[INSTRUCTION_ADDRESS_MODE[value]], CPU_READ(address + 1) + (X & 0xff));
					break;
				case ZPG_Y:
					sprintf(buffer, "[$%.4x]: %s %s [$00%.2x]\n", address, OPCODE_NAME[INSTRUCTION_OPCODE[value]], ADDRESS_MODES_NAME[INSTRUCTION_ADDRESS_MODE[value]], CPU_READ(address + 1) + (Y & 0xff));
					break;
				case IND_Y:
					sprintf(buffer, "[$%.4x]: %s %s [$%.4x]\n", address, OPCODE_NAME[INSTRUCTION_OPCODE[value]], ADDRESS_MODES_NAME[INSTRUCTION_ADDRESS_MODE[value]], ((CPU_READ((uint8_t)(CPU_READ(address+1) + 1)) << 8) | CPU_READ(CPU_READ(address+1))) + Y);
					break;
				default:
					sprintf(buffer, "[$%.4x]: %s %s [$00%.2x]\n", address, OPCODE_NAME[INSTRUCTION_OPCODE[value]], ADDRESS_MODES_NAME[INSTRUCTION_ADDRESS_MODE[value]], CPU_READ(address+1));
					break;
			}
			size ++;
			break;
		case 3:
			switch(adm){
				case ABS_X:
					sprintf(buffer, "[$%.4x]: %s %s [$%.4x]\n", address, OPCODE_NAME[INSTRUCTION_OPCODE[value]], ADDRESS_MODES_NAME[INSTRUCTION_ADDRESS_MODE[value]], ((CPU_READ(address+2)<<8) | CPU_READ(address+1)) + X);
					break;
				case ABS_Y:
					sprintf(buffer, "[$%.4x]: %s %s [$%.4x]\n", address, OPCODE_NAME[INSTRUCTION_OPCODE[value]], ADDRESS_MODES_NAME[INSTRUCTION_ADDRESS_MODE[value]], ((CPU_READ(address+2)<<8) | CPU_READ(address+1)) + Y);
					break;
				case IND:
					tmp = CPU_READ(address+1) | (CPU_READ(address+2)<<8);
					sprintf(buffer, "[$%.4x]: %s %s [$%.4x]\n", address, OPCODE_NAME[INSTRUCTION_OPCODE[value]], ADDRESS_MODES_NAME[INSTRUCTION_ADDRESS_MODE[value]], (CPU_READ((tmp & 0xff00) | ((tmp+1) & 0x00ff))<<8) | (CPU_READ(tmp)));
					break;
				default:
					sprintf(buffer, "[$%.4x]: %s %s [$%.4x]\n", address, OPCODE_NAME[INSTRUCTION_OPCODE[value]], ADDRESS_MODES_NAME[INSTRUCTION_ADDRESS_MODE[value]], (CPU_READ(address+2)<<8) | CPU_READ(address+1));
					break;
			}
			size += 2;
			break;
	}
	return size;
}

void ASM_DISASSEMBLE_SECTION(uint16_t address, uint16_t address_finish){
	while(address < address_finish){
		address += ASM_DISASSEMBLE_EXT(address);
	}
}

void CPU_DUMP(){
	printf("/================\\ \n");
	printf("|    CPU_DUMP    | \n");
	printf("|________________| \n");
	printf("|REGISTERS:      | \n");
	printf("|A: 0x%.2x         | \n", A);
	printf("|X: 0x%.2x         | \n", X);
	printf("|Y: 0x%.2x         | \n", Y);
	printf("|________________| \n");
	printf("|FLAGS:          | \n");
	printf("|C Z I D B 5 V N | \n");
	printf("|%x %x %x %x %x %x %x %x | \n", (F&0x01)>>0, (F&0x02)>>1, (F&0x04)>>2, (F&0x08)>>3, (F&0x10)>>4, (F&0x20)>>5, (F&0x40)>>6, (F&0x80)>>7);
	printf("|________________| \n");
	printf("|POINTERS:       | \n");
	printf("|PC: 0x%.4x      | \n", PC);
	printf("|SP: 0x01%.2x      | \n", SP);
	printf("|C: %.12ld | \n", CPU_CYCLE);
	printf("|________________| \n");
	printf("Last instruction: \n");
	printf("\\================/ \n");
}

void CPU_DUMP_SHORT(){
	printf("_______________\n");
	printf("A: 0x%.2x\n", A);
	printf("X: 0x%.2x\n", X);
	printf("Y: 0x%.2x\n", Y);
	printf("F: 0x%.2x\n", F);
	printf("PC: 0x%.4x\n", PC);
	printf("SP: 0x01%.2x\n\n", SP);
}

void CPU_DUMP_COMPACT(){
	printf("[0x%.4x] - CYC_%ld - A:$%.2x - X:$%.2x - Y:$%.2x - F:$%.2x - SP:$%.2x - ", PC, CPU_CYCLE, A, X, Y, F, SP);
	ASM_DISASSEMBLE_EXT(PREV_PC);
}


void CPU_CLOCK(){
	//https://www.masswerk.at/6502/6502_instruction_set.html#BIT
	//fetch address_mode
	uint8_t instruction = CPU_READ(PC);
	uint16_t address = 0x0000;
	uint16_t tmp_16;
	uint8_t tmp_8;
	uint8_t tmp_8_2;
	uint8_t PC_INCREMENT = INSTRUCTION_BYTES[INSTRUCTION_ADDRESS_MODE[instruction]];
	uint8_t ADD_CYCLE = INSTRUCTION_EXTRA_CYCLES_PAGE_BOUNDARY[instruction];
	PREV_PC = PC;
	
	switch(INSTRUCTION_ADDRESS_MODE[instruction]){
		case ABS:
			address = CPU_READ(PC+1) | (CPU_READ(PC+2)<<8);
			break;
		case ABS_X:
			tmp_8 = CPU_READ(PC+2);
			address = (CPU_READ(PC+1) | (tmp_8<<8)) + X;
			ADD_CYCLE &= ((address & 0xff00) != (tmp_8 << 8));
			break;
		case ABS_Y:
			tmp_8 = CPU_READ(PC+2);
			address = (CPU_READ(PC+1) | (tmp_8<<8)) + Y;
			ADD_CYCLE &= ((address & 0xff00) != (tmp_8 << 8));
			break;
		case IMM:
			address = PC+1;
			break;
		case IND:
			address = CPU_READ(PC+1) | (CPU_READ(PC+2)<<8);
			address = (CPU_READ((address & 0xff00) | ((address+1) & 0x00ff))<<8) | (CPU_READ(address));
			break;
		case X_IND:
			address = CPU_READ((uint8_t)(CPU_READ(PC+1) + X)) | (CPU_READ((uint8_t)(CPU_READ(PC+1) + X + 1))<<8);
			break;
		case IND_Y:
			tmp_8 = CPU_READ(PC+1);
			address = ((CPU_READ((uint8_t)(tmp_8 + 1)) << 8) | CPU_READ(tmp_8)) + Y;
			ADD_CYCLE &= ((address & 0xff00) != (CPU_READ(tmp_8 + 1) << 8));
			break;
		case REL:
			tmp_8 = CPU_READ(PC+1);
			address = PC + (tmp_8 & 0x7f) - (tmp_8 & 0x80);
			break;
		case ZPG:
			address = CPU_READ(PC+1);
			break;
		case ZPG_X:
			address = (CPU_READ(PC+1) + X) & 0xff;
			break;
		case ZPG_Y:
			address = (CPU_READ(PC+1) + Y) & 0xff;
			break;
		default:
			break;
	}
	
	EXECUTION_CYCLES = INSTRUCTION_CYCLES[instruction] + ADD_CYCLE;
	
	//execute
	switch(INSTRUCTION_OPCODE[instruction]){
		case ORA:
			A |= CPU_READ(address);
			FLAG_SET(FLAG_N, A&0x80);
			FLAG_SET(FLAG_Z, !A);
			break;
		case AND:
			A &= CPU_READ(address);
			FLAG_SET(FLAG_N, A&0x80);
			FLAG_SET(FLAG_Z, !A);
			break;
		case EOR:
			A ^= CPU_READ(address);
			FLAG_SET(FLAG_N, A&0x80);
			FLAG_SET(FLAG_Z, !A);
			break;
		case ADC:
			tmp_16 = A + CPU_READ(address) + FLAG_GET(FLAG_C);
			FLAG_SET(FLAG_N, tmp_16&0x0080);
			FLAG_SET(FLAG_Z, !(tmp_16&0x00ff));
			FLAG_SET(FLAG_V, (~((uint16_t)A ^ tmp_16) & ((uint16_t)A ^ tmp_16) & 0x0080) || (FLAG_GET(FLAG_C) && tmp_16==0x00ff));
			FLAG_SET(FLAG_C, tmp_16>0x00ff);
			A = tmp_16 & 0x00ff;
			break;
		case SBC:
			tmp_8 = CPU_READ(address) ^ 0xff;
			tmp_16 = A + tmp_8 + FLAG_GET(FLAG_C);
			FLAG_SET(FLAG_N, tmp_16&0x0080);
			FLAG_SET(FLAG_Z, !(tmp_16&0x00ff));
			FLAG_SET(FLAG_V, (tmp_16 ^ (uint16_t)A) & (tmp_16 ^ (uint16_t)tmp_8) & 0x0080);
			FLAG_SET(FLAG_C, tmp_16&0xff00);
			A = tmp_16 & 0x00ff;
			break;
		case CMP:
			tmp_16 = A - CPU_READ(address);
			FLAG_SET(FLAG_N, tmp_16&0x0080);
			FLAG_SET(FLAG_Z, !(tmp_16&0x00ff));
			FLAG_SET(FLAG_C, !(tmp_16&0xff00));
			break;
		case CPX:
			tmp_16 = X - CPU_READ(address);
			FLAG_SET(FLAG_N, tmp_16&0x0080);
			FLAG_SET(FLAG_Z, !(tmp_16&0x00ff));
			FLAG_SET(FLAG_C, !(tmp_16&0xff00));
			break;
		case CPY:
			tmp_16 = Y - CPU_READ(address);
			FLAG_SET(FLAG_N, tmp_16&0x0080);
			FLAG_SET(FLAG_Z, !(tmp_16&0x00ff));
			FLAG_SET(FLAG_C, !(tmp_16&0xff00));
			break;
		case DEC:
			tmp_8 = CPU_READ(address)-0x01;
			FLAG_SET(FLAG_N, tmp_8&0x80);
			FLAG_SET(FLAG_Z, !tmp_8);
			CPU_WRITE(address, tmp_8);
			break;
		case DEX:
			X--;
			FLAG_SET(FLAG_N, X&0x80);
			FLAG_SET(FLAG_Z, !X);
			break;
		case DEY:
			Y--;
			FLAG_SET(FLAG_N, Y&0x80);
			FLAG_SET(FLAG_Z, !Y);
			break;
		case INC:
			tmp_8 = CPU_READ(address)+0x01;
			FLAG_SET(FLAG_N, tmp_8&0x80);
			FLAG_SET(FLAG_Z, !tmp_8);
			CPU_WRITE(address, tmp_8);
			break;
		case INX:
			X++;
			FLAG_SET(FLAG_N, X&0x80);
			FLAG_SET(FLAG_Z, !X);
			break;
		case INY:
			Y++;
			FLAG_SET(FLAG_N, Y&0x80);
			FLAG_SET(FLAG_Z, !Y);
			break;
		case ASL:
			if (INSTRUCTION_ADDRESS_MODE[instruction] == ACC){
				FLAG_SET(FLAG_C, A>>7);
				A = A<<1;
				FLAG_SET(FLAG_N, A&0x80);
				FLAG_SET(FLAG_Z, !A);
			} else {
				tmp_8 = CPU_READ(address);
				FLAG_SET(FLAG_C, tmp_8>>7);
				tmp_8 = tmp_8<<1;
				FLAG_SET(FLAG_N, tmp_8&0x80);
				FLAG_SET(FLAG_Z, !tmp_8);
				CPU_WRITE(address, tmp_8);
			}
			break;
		case ROL:
			if (INSTRUCTION_ADDRESS_MODE[instruction] == ACC){
				tmp_8 = A>>7;
				A = (A<<1) | FLAG_GET(FLAG_C);
				FLAG_SET(FLAG_C, tmp_8);
				FLAG_SET(FLAG_N, A&0x80);
				FLAG_SET(FLAG_Z, !A);
			} else {
				tmp_8 = CPU_READ(address);
				tmp_8_2 = tmp_8>>7;
				tmp_8 = (tmp_8<<1) | FLAG_GET(FLAG_C);
				CPU_WRITE(address, tmp_8);
				FLAG_SET(FLAG_C, tmp_8_2);
				FLAG_SET(FLAG_N, tmp_8&0x80);
				FLAG_SET(FLAG_Z, !tmp_8);
			}
			break;
		case LSR:
			if (INSTRUCTION_ADDRESS_MODE[instruction] == ACC){
				FLAG_SET(FLAG_C, A&0x01);
				A = A>>1;
				FLAG_SET(FLAG_N, 0);
				FLAG_SET(FLAG_Z, !A);
			} else {
				tmp_8 = CPU_READ(address);
				FLAG_SET(FLAG_C, tmp_8&0x01);
				tmp_8 = tmp_8>>1;
				FLAG_SET(FLAG_N, 0);
				FLAG_SET(FLAG_Z, !tmp_8);
				CPU_WRITE(address, tmp_8);
			}
			break;
		case ROR:
			if (INSTRUCTION_ADDRESS_MODE[instruction] == ACC){
				tmp_8 = A&0x01;
				A = (A>>1) | (FLAG_GET(FLAG_C)<<7);
				FLAG_SET(FLAG_C, tmp_8);
				FLAG_SET(FLAG_N, A&0x80);
				FLAG_SET(FLAG_Z, !A);
			} else {
				tmp_8 = CPU_READ(address);
				tmp_8_2 = tmp_8&0x01;
				tmp_8 = (tmp_8>>1) | (FLAG_GET(FLAG_C)<<7);
				CPU_WRITE(address, tmp_8);
				FLAG_SET(FLAG_C, tmp_8_2);
				FLAG_SET(FLAG_N, tmp_8&0x80);
				FLAG_SET(FLAG_Z, !tmp_8);
			}
			break;
		
		case LDA:
			A = CPU_READ(address);
			FLAG_SET(FLAG_N, A&0x80);
			FLAG_SET(FLAG_Z, !A);
			break;
		case STA:
			CPU_WRITE(address, A);
			break;
		case LDX:
			X = CPU_READ(address);
			FLAG_SET(FLAG_N, X&0x80);
			FLAG_SET(FLAG_Z, !X);
			break;
		case LDY:
			Y = CPU_READ(address);
			FLAG_SET(FLAG_N, Y&0x80);
			FLAG_SET(FLAG_Z, !Y);
			break;
		case STX:
			CPU_WRITE(address, X);
			break;
		case STY:
			CPU_WRITE(address, Y);
			break;
		case TAX:
			X = A;
			FLAG_SET(FLAG_N, X&0x80);
			FLAG_SET(FLAG_Z, !X);
			break;
		case TXA:
			A = X;
			FLAG_SET(FLAG_N, A&0x80);
			FLAG_SET(FLAG_Z, !A);
			break;
		case TAY:
			Y = A;
			FLAG_SET(FLAG_N, Y&0x80);
			FLAG_SET(FLAG_Z, !Y);
			break;
		case TYA:
			A = Y;
			FLAG_SET(FLAG_N, A&0x80);
			FLAG_SET(FLAG_Z, !A);
			break;
		case TSX:
			X = SP;
			FLAG_SET(FLAG_N, X&0x80);
			FLAG_SET(FLAG_Z, !X);
			break;
		case TXS:
			SP = X;
			break;
		case PLA:
			A = PULL();
			FLAG_SET(FLAG_N, A&0x80);
			FLAG_SET(FLAG_Z, !A);
			break;
		case PHA:
			PUSH(A);
			break;
		case PLP:
			F = (PULL() & ~(FLAG_B | FLAG_5)) | (F & (FLAG_B | FLAG_5));
			break;
		case PHP:
			PUSH(F | FLAG_5 | FLAG_B);
			break;
		
		case BPL:
			if (!FLAG_GET(FLAG_N)){
				if ((address & 0xff00) != ((PC + 0x04) & 0xff00)){EXECUTION_CYCLES++;}
				PC = address;
				EXECUTION_CYCLES++;
			}
			break;
		case BMI:
			if (FLAG_GET(FLAG_N)){
				if ((address & 0xff00) != ((PC + 0x04) & 0xff00)){EXECUTION_CYCLES++;}
				PC = address;
				EXECUTION_CYCLES++;
			}
			break;
		case BVC:
			if (!FLAG_GET(FLAG_V)){
				if ((address & 0xff00) != ((PC + 0x04) & 0xff00)){EXECUTION_CYCLES++;}
				PC = address;
				EXECUTION_CYCLES++;
			}
			break;
		case BVS:
			if (FLAG_GET(FLAG_V)){
				if ((address & 0xff00) != ((PC + 0x04) & 0xff00)){EXECUTION_CYCLES++;}
				PC = address;
				EXECUTION_CYCLES++;
			}
			break;
		case BCC:
			if (!FLAG_GET(FLAG_C)){
				if ((address & 0xff00) != ((PC + 0x04) & 0xff00)){EXECUTION_CYCLES++;}
				PC = address;
				EXECUTION_CYCLES++;
			}
			break;
		case BCS:
			if (FLAG_GET(FLAG_C)){
				if ((address & 0xff00) != ((PC + 0x04) & 0xff00)){EXECUTION_CYCLES++;}
				PC = address;
				EXECUTION_CYCLES++;
			}
			break;
		case BNE:
			if (!FLAG_GET(FLAG_Z)){
				if ((address & 0xff00) != ((PC + 0x04) & 0xff00)){EXECUTION_CYCLES++;}
				PC = address;
				EXECUTION_CYCLES++;
			}
			break;
		case BEQ:
			if (FLAG_GET(FLAG_Z)){
				if ((address & 0xff00) != ((PC + 0x04) & 0xff00)){EXECUTION_CYCLES++;}
				PC = address;
				EXECUTION_CYCLES++;
			}
			break;
		
		case BRK:
			PUSH((PC + 0x02) & 0x00ff);
			PUSH(((PC + 0x02) & 0xff00) >> 8);
			FLAG_SET(FLAG_I, 1);
			PUSH(F | FLAG_B | FLAG_5);
			PC = CPU_READ(IRQ) | (CPU_READ(IRQ+1)<<8);
			break;
		case RTI:
			F = (PULL() & ~(FLAG_5 | FLAG_B)) | (F & (FLAG_5 | FLAG_B));
			PC = (PULL() | (PULL()<<8)) - 0x01;
			break;
		case JSR:
			PUSH(((PC + 0x02) & 0xff00) >> 8);
			PUSH((PC + 0x02) & 0x00ff);
			PC = address - 0x03;
			break;
		case RTS:
			PC = (PULL() | (PULL()<<8));
			break;
		case JMP:
			PC = address - 0x0003;
			break;
		case BIT:
			tmp_8 = CPU_READ(address);
			FLAG_SET(FLAG_N, tmp_8&FLAG_N);
			FLAG_SET(FLAG_V, tmp_8&FLAG_V);
			FLAG_SET(FLAG_Z, !(tmp_8&A));
			break;
		case CLC:
			F &= ~FLAG_C;
			break;
		case SEC:
			F |= FLAG_C;
			break;
		case CLD:
			F &= ~FLAG_D;
			break;
		case SED:
			F |= FLAG_D;
			break;
		case CLI:
			F &= ~FLAG_I;
			break;
		case SEI:
			F |= FLAG_I;
			break;
		case CLV:
			F &= ~FLAG_V;
			break;
		case NOP:
			break;
		
		//Illegal opcodes
		case DCP:
			tmp_8 = CPU_READ(address) - 1;
			CPU_WRITE(address, tmp_8);
			tmp_16 = A - tmp_8;
			FLAG_SET(FLAG_N, tmp_16&0x0080);
			FLAG_SET(FLAG_Z, !(tmp_16&0x00ff));
			FLAG_SET(FLAG_C, !(tmp_16&0xff00));
			break;
		case ISC:
			tmp_8 = CPU_READ(address)+0x01;
			CPU_WRITE(address, tmp_8);
			tmp_8 = CPU_READ(address) ^ 0xff;
			tmp_16 = A + tmp_8 + FLAG_GET(FLAG_C);
			FLAG_SET(FLAG_N, tmp_16&0x0080);
			FLAG_SET(FLAG_Z, !(tmp_16&0x00ff));
			FLAG_SET(FLAG_V, (tmp_16 ^ (uint16_t)A) & (tmp_16 ^ (uint16_t)tmp_8) & 0x0080);
			FLAG_SET(FLAG_C, tmp_16&0xff00);
			A = tmp_16 & 0x00ff;
			break;
		case LAX:
			A = CPU_READ(address);
			X = A;
			FLAG_SET(FLAG_N, A&0x80);
			FLAG_SET(FLAG_Z, !A);
			break;
		case RLA:
			tmp_8 = CPU_READ(address);
			tmp_8_2 = tmp_8>>7;
			tmp_8 = (tmp_8<<1) | FLAG_GET(FLAG_C);
			CPU_WRITE(address, tmp_8);
			FLAG_SET(FLAG_C, tmp_8_2);
			A &= tmp_8;
			FLAG_SET(FLAG_N, A&0x80);
			FLAG_SET(FLAG_Z, !A);
			break;
		case RRA:
			tmp_8 = CPU_READ(address);
			tmp_8_2 = tmp_8&0x01;
			tmp_8 = (tmp_8>>1) | (FLAG_GET(FLAG_C)<<7);
			CPU_WRITE(address, tmp_8);
			FLAG_SET(FLAG_C, tmp_8_2);
			tmp_16 = A + tmp_8 + FLAG_GET(FLAG_C);
			FLAG_SET(FLAG_N, tmp_16&0x0080);
			FLAG_SET(FLAG_Z, !(tmp_16&0x00ff));
			FLAG_SET(FLAG_V, (~((uint16_t)A ^ tmp_16) & ((uint16_t)A ^ tmp_16) & 0x0080) || (FLAG_GET(FLAG_C) && tmp_16==0x00ff));
			FLAG_SET(FLAG_C, tmp_16>0x00ff);
			A = tmp_16 & 0x00ff;
			break;
		case SAX:
			CPU_WRITE(address, A & X);
			break;
		case SLO:
			tmp_8 = CPU_READ(address);
			FLAG_SET(FLAG_C, tmp_8>>7);
			tmp_8 = tmp_8<<1;
			CPU_WRITE(address, tmp_8);
			A |= tmp_8;
			FLAG_SET(FLAG_N, A&0x80);
			FLAG_SET(FLAG_Z, !A);
			break;
		case SRE:
			tmp_8 = CPU_READ(address);
			FLAG_SET(FLAG_C, tmp_8&0x01);
			tmp_8 = tmp_8>>1;
			CPU_WRITE(address, tmp_8);
			A ^= tmp_8;
			FLAG_SET(FLAG_N, A&0x80);
			FLAG_SET(FLAG_Z, !A);
			break;
		case USBC:
			tmp_8 = CPU_READ(address) ^ 0xff;
			tmp_16 = A + tmp_8 + FLAG_GET(FLAG_C);
			FLAG_SET(FLAG_N, tmp_16&0x0080);
			FLAG_SET(FLAG_Z, !(tmp_16&0x00ff));
			FLAG_SET(FLAG_V, (tmp_16 ^ (uint16_t)A) & (tmp_16 ^ (uint16_t)tmp_8) & 0x0080);
			FLAG_SET(FLAG_C, tmp_16&0xff00);
			A = tmp_16 & 0x00ff;
			break;
		
		//Useless illegal instructions
		case ALR:
			A &= CPU_READ(address);
			FLAG_SET(FLAG_N, A&0x80);
			tmp_8 = CPU_READ(address);
			FLAG_SET(FLAG_C, tmp_8&0x01);
			FLAG_SET(FLAG_N, 0);
			FLAG_SET(FLAG_Z, !(tmp_8>>1));
			break;
		case ANC:
			A &= CPU_READ(address);
			FLAG_SET(FLAG_N, A&0x80);
			FLAG_SET(FLAG_Z, !A);
			FLAG_SET(FLAG_C, A&0x80);
			break;
		case ARR:
			A &= CPU_READ(address);
			tmp_8 = A&0x01;
			A = (A>>1) | (FLAG_GET(FLAG_C)<<7);
			FLAG_SET(FLAG_N, A&0x80);
			FLAG_SET(FLAG_Z, !A);
			FLAG_SET(FLAG_C, A&0x40);
			FLAG_SET(FLAG_V, (A&0x40) & ~(A&0x20));
			break;
		case LAS:
			A = CPU_READ(address) & SP;
			X = A;
			SP = A;
			FLAG_SET(FLAG_N, A&0x80);
			FLAG_SET(FLAG_Z, !A);
			break;
		case SBX:
			X &= A;
			tmp_16 = X - CPU_READ(address);
			FLAG_SET(FLAG_N, tmp_16&0x0080);
			FLAG_SET(FLAG_Z, !(tmp_16&0x00ff));
			FLAG_SET(FLAG_C, !(tmp_16&0xff00));
			break;
		
		//Unstable illegal instructions
		case SHA:
			break;
		case SHX:
			break;
		case SHY:
			break;
		case TAS:
			break;
		
		//Highly unstable illegal instructions
		case ANE:
			break;
		case LXA:
			break;
			
		//System crashing illegal instructions
		case JAM:
			break;
		
		default:
			printf("Undefined operation: ");
			//INSTRUCTION_PRINT(instruction);
			ASM_DISASSEMBLE_EXT(PC);
			break;
	}
	PC += PC_INCREMENT;
	
	//CPU_CYCLE += EXECUTION_CYCLES;
}


