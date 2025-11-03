#ifndef CPU_H
#define CPU_H

#include <stdint.h>
#include <stdio.h>
#include "BUS.h"

extern uint8_t A;
extern uint8_t X;
extern uint8_t Y;
extern uint16_t PC;
extern uint16_t PREV_PC;
extern uint8_t SP; // + 0x0100
extern uint8_t F;
extern long CPU_CYCLE;
extern uint8_t EXECUTION_CYCLES;

extern uint16_t NMI;
extern uint16_t RES;
extern uint16_t IRQ;


void PUSH(uint8_t data);

uint8_t PULL();

extern const char* ADDRESS_MODES_NAME[14];


enum ADDRESS_MODES{
	ABS, 
	ABS_X, 
	ABS_Y, 
	IMM, 
	IND, 
	X_IND, 
	IND_Y, 
	REL, 
	ZPG, 
	ZPG_X, 
	ZPG_Y, 
	ACC, 
	IMPL, 
	NON, 
};

extern uint8_t INSTRUCTION_BYTES[14];

extern const char* OPCODE_NAME[77];

enum OPCODE{
	ORA,    // ACC := ACC | [address]
    AND,    // ACC := ACC & [address]
    EOR,    // ACC := ACC ^ [address]
    ADC,    // ACC := ACC + [address]
    SBC,    // ACC := ACC - [address]
    CMP,    // ACC - [address]
    CPX,    // X - [address]
    CPY,    // Y - [address]
    DEC,    // [address] := [address]-1
    DEX,    // X := X-1
    DEY,    // Y := Y-1
    INC,    // [address] := [address]+1
    INX,    // X := X+1
    INY,    // Y := Y+1
    ASL,    // [address] := [address] << 1
    ROL,    // [address] := ([address] << 1) + FLAG.C
    LSR,    // [address] := [address] >> 1
    ROR,    // [address] := ([address] >> 1) + (FLAG.C << 7)
    
    // Move commands
    LDA,    // ACC := [address]
    STA,    // [address] := ACC
    LDX,    // X := [address]
    STX,    // [address] := X
    LDY,    // Y := [address]
    STY,    // [address] := Y
    TAX,    // X := ACC
    TXA,    // ACC := X
    TAY,    // Y := ACC
    TYA,    // ACC := Y
    TSX,    // X := [SP]
    TXS,    // [SP] := X
    PLA,    // SP++, ACC := [SP]        //Pull to acc
    PHA,    // [SP] := ACC, SP--;       //Push from acc
    PLP,    // SP++, SR := [SP]         //Pull to status-register
    PHP,    // [SP] := SR, SP--;        //push from status-register
    
    // Jump/Flag commands
    BPL,    // branch on N=0
    BMI,    // branch on N=1
    BVC,    // branch on V=0
    BVS,    // branch on V=1
    BCC,    // branch on C=0
    BCS,    // branch on C=1
    BNE,    // branch on Z=0
    BEQ,    // branch on Z=1
    BRK,    // [SP] := PC, SP--, [SP] := SR, PC := $FFFE
    RTI,    // SR := [SP], SP++, PC := [SP]
    JSR,    // [SP] := PC, SR--, PC := [address]
    RTS,    // SP++, PC := [SP]
    JMP,    // PC := [address]      //or PC := address???
    BIT,    // FLAG.N := b7, FLAG.V := b6, FLAG.Z := ACC & [address]
    CLC,    // FLAG.C := 0
    SEC,    // FLAG.C := 1
    CLD,    // FLAG.D := 0
    SED,    // FLAG.D := 1
    CLI,    // FLAG.I := 0
    SEI,    // FLAG.I := 1
    CLV,    // FLAG.V := 0
    NOP,    // does nothing, but also catches all illegal instructions
    
	//Illegal Opcodes
	ALR, 
	ANC, 
	ANE, 
	ARR, 
	DCP, 
	ISC, 
	LAS, 
	LAX, 
	LXA, 
	RLA, 
	RRA, 
	SAX, 
	SBX, 
	SHA, 
	SHX, 
	SHY, 
	SLO, 
	SRE, 
	TAS, 
	USBC, 
	JAM
};



extern uint8_t INSTRUCTION_OPCODE[0x100];

extern uint8_t INSTRUCTION_ADDRESS_MODE[0x100];

extern uint8_t INSTRUCTION_CYCLES[0x100];

extern uint8_t INSTRUCTION_EXTRA_CYCLES_PAGE_BOUNDARY[0x100];

void INSTRUCTION_PRINT(uint8_t instruction);

extern uint8_t FLAG_C, FLAG_Z, FLAG_I, FLAG_D, FLAG_B, FLAG_5, FLAG_V, FLAG_N;

uint8_t FLAG_GET(uint8_t flag);

void FLAG_SET(uint8_t flag, uint16_t value);


void CPU_RES();

void CPU_IRQ();

void CPU_NMI();


uint8_t ASM_DISASSEMBLE_EXT(uint16_t address);

uint8_t ASM_DISASSEMBLE(uint16_t address, char* buffer);

void ASM_DISASSEMBLE_SECTION(uint16_t address, uint16_t address_finish);

void CPU_DUMP();

void CPU_DUMP_SHORT();

void CPU_DUMP_COMPACT();

void CPU_CLOCK();


#endif



