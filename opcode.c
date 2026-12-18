#define OPCODE_C

#include "opcode.h"
#include "cpu.h"
#include "cpuOperations.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

uint8_t runOpcode(struct i8080 *cpu) {
	byte op0 = memRead(cpu, cpu->PC);
	byte op1 = memRead(cpu, (word)(cpu->PC + 1));
	byte op2 = memRead(cpu, (word)(cpu->PC + 2));
	Flags *flags = &cpu->flags;

	switch(op0) {
		case 0x00: // NOP
		case 0x08: // Undocumented NOP
		case 0x10: // Undocumented NOP
		case 0x18: // Undocumented NOP
		case 0x20: // Undocumented NOP
		case 0x28: // Undocumented NOP
		case 0x30: // Undocumented NOP
		case 0x38: { // Undocumented NOP
			cpu->PC = (word)(cpu->PC + 1);
			return 4;
		}
		case 0x01: { // LXI B, D16
			return LXI(op1, op2, &cpu->B, &cpu->C, &cpu->PC);
		}
		case 0x02: { // STAX B
			memWrite(cpu, cpu->BC, cpu->A);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x03: { // INX B
			cpu->BC = (word)(cpu->BC + 1);
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x04: { // INR B
			cpu->PC = (word)(cpu->PC + 1);
			return INR(&cpu->B, flags);
		}
		case 0x05: { // DCR B
			cpu->PC = (word)(cpu->PC + 1);
			return DCR(&cpu->B, flags);
		}
		case 0x06: { // MVI B, D8
			cpu->B = op1;
			cpu->PC = (word)(cpu->PC + 2);
			return 7;
		}
		case 0x07: { // RLC
			cpu->PC = (word)(cpu->PC + 1);
			return RLC(&cpu->A, flags);
		}
		case 0x09: { // DAD B
			cpu->PC = (word)(cpu->PC + 1);
			return DAD(&cpu->HL, &cpu->BC, flags);
		}
		case 0x0A: { // LDAX B
			cpu->A = memRead(cpu, cpu->BC);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x0B: { // DCX B
			cpu->BC = (word)(cpu->BC - 1);
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x0C: { // INR C
			cpu->PC = (word)(cpu->PC + 1);
			return INR(&cpu->C, flags);
		}
		case 0x0D: { // DCR C
			cpu->PC = (word)(cpu->PC + 1);
			return DCR(&cpu->C, flags);
		}
		case 0x0E: { // MVI C, D8
			cpu->C = op1;
			cpu->PC = (word)(cpu->PC + 2);
			return 7;
		}
		case 0x0F: { // RRC
			cpu->PC = (word)(cpu->PC + 1);
			return RRC(&cpu->A, flags);
		}
		case 0x11: { // LXI D, D16
			return LXI(op1, op2, &cpu->D, &cpu->E, &cpu->PC);
		}
		case 0x12: { // STAX D
			memWrite(cpu, cpu->DE, cpu->A);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x13: { // INX D
			cpu->DE = (word)(cpu->DE + 1);
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x14: { // INR D
			cpu->PC = (word)(cpu->PC + 1);
			return INR(&cpu->D, flags);
		}
		case 0x15: { // DCR D
			cpu->PC = (word)(cpu->PC + 1);
			return DCR(&cpu->D, flags);
		}
		case 0x16: { // MVI D, D8
			cpu->D = op1;
			cpu->PC = (word)(cpu->PC + 2);
			return 7;
		}
		case 0x17: { // RAL
			cpu->PC = (word)(cpu->PC + 1);
			return RAL(&cpu->A, flags);
		}
		case 0x19: { // DAD D
			cpu->PC = (word)(cpu->PC + 1);
			return DAD(&cpu->HL, &cpu->DE, flags);
		}
		case 0x1A: { // LDAX D
			cpu->A = memRead(cpu, cpu->DE);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x1B: { // DCX D
			cpu->DE = (word)(cpu->DE - 1);
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x1C: { // INR E
			cpu->PC = (word)(cpu->PC + 1);
			return INR(&cpu->E, flags);
		}
		case 0x1D: { // DCR E
			cpu->PC = (word)(cpu->PC + 1);
			return DCR(&cpu->E, flags);
		}
		case 0x1E: { // MVI E, D8
			cpu->E = op1;
			cpu->PC = (word)(cpu->PC + 2);
			return 7;
		}
		case 0x1F: { // RAR
			cpu->PC = (word)(cpu->PC + 1);
			return RAR(&cpu->A, flags);
		}
		case 0x21: { // LXI H, D16
			return LXI(op1, op2, &cpu->H, &cpu->L, &cpu->PC);
		}
		case 0x22: { // SHLD adr
			return SHLD(cpu, op1, op2);
		}
		case 0x23: { // INX H
			cpu->HL = (word)(cpu->HL + 1);
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x24: { // INR H
			cpu->PC = (word)(cpu->PC + 1);
			return INR(&cpu->H, flags);
		}
		case 0x25: { // DCR H
			cpu->PC = (word)(cpu->PC + 1);
			return DCR(&cpu->H, flags);
		}
		case 0x26: { // MVI H, D8
			cpu->H = op1;
			cpu->PC = (word)(cpu->PC + 2);
			return 7;
		}
		case 0x27: { // DAA
			cpu->PC = (word)(cpu->PC + 1);
			return DAA(&cpu->A, flags);
		}
		case 0x29: { // DAD H
			cpu->PC = (word)(cpu->PC + 1);
			return DAD(&cpu->HL, &cpu->HL, flags);
		}
		case 0x2A: { // LHLD adr
			return LHLD(cpu, op1, op2);
		}
		case 0x2B: { // DCX H
			cpu->HL = (word)(cpu->HL - 1);
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x2C: { // INR L
			cpu->PC = (word)(cpu->PC + 1);
			return INR(&cpu->L, flags);
		}
		case 0x2D: { // DCR L
			cpu->PC = (word)(cpu->PC + 1);
			return DCR(&cpu->L, flags);
		}
		case 0x2E: { // MVI L, D8
			cpu->L = op1;
			cpu->PC = (word)(cpu->PC + 2);
			return 7;
		}
		case 0x2F: { // CMA
			cpu->A ^= 0xFF;
			cpu->PC = (word)(cpu->PC + 1);
			return 4;
		}
		case 0x31: { // LXI SP, D16
			return LXISP(op1, op2, &cpu->SP, &cpu->PC);
		}
		case 0x32: { // STA adr
			word adr = (word)(((word)op2 << 8) | op1);
			memWrite(cpu, adr, cpu->A);
			cpu->PC = (word)(cpu->PC + 3);
			return 13;
		}
		case 0x33: { // INX SP
			cpu->SP = (word)(cpu->SP + 1);
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x34: { // INR M
			byte val = memRead(cpu, cpu->HL);
			INR(&val, flags);
			memWrite(cpu, cpu->HL, val);
			cpu->PC = (word)(cpu->PC + 1);
			return 10;
		}
		case 0x35: { // DCR M
			byte val = memRead(cpu, cpu->HL);
			DCR(&val, flags);
			memWrite(cpu, cpu->HL, val);
			cpu->PC = (word)(cpu->PC + 1);
			return 10;
		}
		case 0x36: { // MVI M, D8
			memWrite(cpu, cpu->HL, op1);
			cpu->PC = (word)(cpu->PC + 2);
			return 10;
		}
		case 0x37: { // STC
			flags->cy = 1;
			cpu->PC = (word)(cpu->PC + 1);
			return 4;
		}
		case 0x39: { // DAD SP
			cpu->PC = (word)(cpu->PC + 1);
			return DAD(&cpu->HL, &cpu->SP, flags);
		}
		case 0x3A: { // LDA adr
			return LDA(cpu, op1, op2);
		}
		case 0x3B: { // DCX SP
			cpu->SP = (word)(cpu->SP - 1);
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x3C: { // INR A
			cpu->PC = (word)(cpu->PC + 1);
			return INR(&cpu->A, flags);
		}
		case 0x3D: { // DCR A
			cpu->PC = (word)(cpu->PC + 1);
			return DCR(&cpu->A, flags);
		}
		case 0x3E: { // MVI A, D8
			cpu->A = op1;
			cpu->PC = (word)(cpu->PC + 2);
			return 7;
		}
		case 0x3F: { // CMC
			flags->cy ^= 0x01;
			cpu->PC = (word)(cpu->PC + 1);
			return 4;
		}
		case 0x40: { // MOV B, B
			cpu->B = cpu->B;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x41: { // MOV B, C
			cpu->B = cpu->C;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x42: { // MOV B, D
			cpu->B = cpu->D;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x43: { // MOV B, E
			cpu->B = cpu->E;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x44: { // MOV B, H
			cpu->B = cpu->H;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x45: { // MOV B, L
			cpu->B = cpu->L;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x46: { // MOV B, M
			cpu->B = memRead(cpu, cpu->HL);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x47: { // MOV B, A
			cpu->B = cpu->A;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x48: { // MOV C, B
			cpu->C = cpu->B;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x49: { // MOV C, C
			cpu->C = cpu->C;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x4A: { // MOV C, D
			cpu->C = cpu->D;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x4B: { // MOV C, E
			cpu->C = cpu->E;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x4C: { // MOV C, H
			cpu->C = cpu->H;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x4D: { // MOV C, L
			cpu->C = cpu->L;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x4E: { // MOV C, M
			cpu->C = memRead(cpu, cpu->HL);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x4F: { // MOV C, A
			cpu->C = cpu->A;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x50: { // MOV D, B
			cpu->D = cpu->B;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x51: { // MOV D, C
			cpu->D = cpu->C;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x52: { // MOV D, D
			cpu->D = cpu->D;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x53: { // MOV D, E
			cpu->D = cpu->E;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x54: { // MOV D, H
			cpu->D = cpu->H;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x55: { // MOV D, L
			cpu->D = cpu->L;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x56: { // MOV D, M
			cpu->D = memRead(cpu, cpu->HL);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x57: { // MOV D, A
			cpu->D = cpu->A;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x58: { // MOV E, B
			cpu->E = cpu->B;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x59: { // MOV E, C
			cpu->E = cpu->C;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x5A: { // MOV E, D
			cpu->E = cpu->D;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x5B: { // MOV E, E
			cpu->E = cpu->E;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x5C: { // MOV E, H
			cpu->E = cpu->H;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x5D: { // MOV E, L
			cpu->E = cpu->L;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x5E: { // MOV E, M
			cpu->E = memRead(cpu, cpu->HL);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x5F: { // MOV E, A
			cpu->E = cpu->A;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x60: { // MOV H, B
			cpu->H = cpu->B;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x61: { // MOV H, C
			cpu->H = cpu->C;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x62: { // MOV H, D
			cpu->H = cpu->D;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x63: { // MOV H, E
			cpu->H = cpu->E;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x64: { // MOV H, H
			cpu->H = cpu->H;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x65: { // MOV H, L
			cpu->H = cpu->L;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x66: { // MOV H, M
			cpu->H = memRead(cpu, cpu->HL);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x67: { // MOV H, A
			cpu->H = cpu->A;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x68: { // MOV L, B
			cpu->L = cpu->B;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x69: { // MOV L, C
			cpu->L = cpu->C;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x6A: { // MOV L, D
			cpu->L = cpu->D;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x6B: { // MOV L, E
			cpu->L = cpu->E;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x6C: { // MOV L, H
			cpu->L = cpu->H;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x6D: { // MOV L, L
			cpu->L = cpu->L;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x6E: { // MOV L, M
			cpu->L = memRead(cpu, cpu->HL);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x6F: { // MOV L, A
			cpu->L = cpu->A;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x70: { // MOV M, B
			memWrite(cpu, cpu->HL, cpu->B);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x71: { // MOV M, C
			memWrite(cpu, cpu->HL, cpu->C);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x72: { // MOV M, D
			memWrite(cpu, cpu->HL, cpu->D);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x73: { // MOV M, E
			memWrite(cpu, cpu->HL, cpu->E);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x74: { // MOV M, H
			memWrite(cpu, cpu->HL, cpu->H);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x75: { // MOV M, L
			memWrite(cpu, cpu->HL, cpu->L);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x76: { // HLT
			cpu->halted = true;
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x77: { // MOV M, A
			memWrite(cpu, cpu->HL, cpu->A);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x78: { // MOV A, B
			cpu->A = cpu->B;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x79: { // MOV A, C
			cpu->A = cpu->C;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x7A: { // MOV A, D
			cpu->A = cpu->D;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x7B: { // MOV A, E
			cpu->A = cpu->E;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x7C: { // MOV A, H
			cpu->A = cpu->H;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x7D: { // MOV A, L
			cpu->A = cpu->L;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x7E: { // MOV A, M
			cpu->A = memRead(cpu, cpu->HL);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x7F: { // MOV A, A
			cpu->A = cpu->A;
			cpu->PC = (word)(cpu->PC + 1);
			return 5;
		}
		case 0x80: { // ADD B
			cpu->PC = (word)(cpu->PC + 1);
			return ADD(&cpu->A, cpu->B, flags);
		}
		case 0x81: { // ADD C
			cpu->PC = (word)(cpu->PC + 1);
			return ADD(&cpu->A, cpu->C, flags);
		}
		case 0x82: { // ADD D
			cpu->PC = (word)(cpu->PC + 1);
			return ADD(&cpu->A, cpu->D, flags);
		}
		case 0x83: { // ADD E
			cpu->PC = (word)(cpu->PC + 1);
			return ADD(&cpu->A, cpu->E, flags);
		}
		case 0x84: { // ADD H
			cpu->PC = (word)(cpu->PC + 1);
			return ADD(&cpu->A, cpu->H, flags);
		}
		case 0x85: { // ADD L
			cpu->PC = (word)(cpu->PC + 1);
			return ADD(&cpu->A, cpu->L, flags);
		}
		case 0x86: { // ADD M
			ADD(&cpu->A, memRead(cpu, cpu->HL), flags);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x87: { // ADD A
			cpu->PC = (word)(cpu->PC + 1);
			return ADD(&cpu->A, cpu->A, flags);
		}
		case 0x88: { // ADC B
			cpu->PC = (word)(cpu->PC + 1);
			return ADC(&cpu->A, cpu->B, flags);
		}
		case 0x89: { // ADC C
			cpu->PC = (word)(cpu->PC + 1);
			return ADC(&cpu->A, cpu->C, flags);
		}
		case 0x8A: { // ADC D
			cpu->PC = (word)(cpu->PC + 1);
			return ADC(&cpu->A, cpu->D, flags);
		}
		case 0x8B: { // ADC E
			cpu->PC = (word)(cpu->PC + 1);
			return ADC(&cpu->A, cpu->E, flags);
		}
		case 0x8C: { // ADC H
			cpu->PC = (word)(cpu->PC + 1);
			return ADC(&cpu->A, cpu->H, flags);
		}
		case 0x8D: { // ADC L
			cpu->PC = (word)(cpu->PC + 1);
			return ADC(&cpu->A, cpu->L, flags);
		}
		case 0x8E: { // ADC M
			ADC(&cpu->A, memRead(cpu, cpu->HL), flags);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x8F: { // ADC A
			cpu->PC = (word)(cpu->PC + 1);
			return ADC(&cpu->A, cpu->A, flags);
		}
		case 0x90: { // SUB B
			cpu->PC = (word)(cpu->PC + 1);
			return SUB(&cpu->A, cpu->B, flags);
		}
		case 0x91: { // SUB C
			cpu->PC = (word)(cpu->PC + 1);
			return SUB(&cpu->A, cpu->C, flags);
		}
		case 0x92: { // SUB D
			cpu->PC = (word)(cpu->PC + 1);
			return SUB(&cpu->A, cpu->D, flags);
		}
		case 0x93: { // SUB E
			cpu->PC = (word)(cpu->PC + 1);
			return SUB(&cpu->A, cpu->E, flags);
		}
		case 0x94: { // SUB H
			cpu->PC = (word)(cpu->PC + 1);
			return SUB(&cpu->A, cpu->H, flags);
		}
		case 0x95: { // SUB L
			cpu->PC = (word)(cpu->PC + 1);
			return SUB(&cpu->A, cpu->L, flags);
		}
		case 0x96: { // SUB M
			SUB(&cpu->A, memRead(cpu, cpu->HL), flags);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x97: { // SUB A
			cpu->PC = (word)(cpu->PC + 1);
			return SUB(&cpu->A, cpu->A, flags);
		}
		case 0x98: { // SBB B
			cpu->PC = (word)(cpu->PC + 1);
			return SBB(&cpu->A, cpu->B, flags);
		}
		case 0x99: { // SBB C
			cpu->PC = (word)(cpu->PC + 1);
			return SBB(&cpu->A, cpu->C, flags);
		}
		case 0x9A: { // SBB D
			cpu->PC = (word)(cpu->PC + 1);
			return SBB(&cpu->A, cpu->D, flags);
		}
		case 0x9B: { // SBB E
			cpu->PC = (word)(cpu->PC + 1);
			return SBB(&cpu->A, cpu->E, flags);
		}
		case 0x9C: { // SBB H
			cpu->PC = (word)(cpu->PC + 1);
			return SBB(&cpu->A, cpu->H, flags);
		}
		case 0x9D: { // SBB L
			cpu->PC = (word)(cpu->PC + 1);
			return SBB(&cpu->A, cpu->L, flags);
		}
		case 0x9E: { // SBB M
			SBB(&cpu->A, memRead(cpu, cpu->HL), flags);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0x9F: { // SBB A
			cpu->PC = (word)(cpu->PC + 1);
			return SBB(&cpu->A, cpu->A, flags);
		}
		case 0xA0: { // ANA B
			cpu->PC = (word)(cpu->PC + 1);
			return ANA(&cpu->A, cpu->B, flags);
		}
		case 0xA1: { // ANA C
			cpu->PC = (word)(cpu->PC + 1);
			return ANA(&cpu->A, cpu->C, flags);
		}
		case 0xA2: { // ANA D
			cpu->PC = (word)(cpu->PC + 1);
			return ANA(&cpu->A, cpu->D, flags);
		}
		case 0xA3: { // ANA E
			cpu->PC = (word)(cpu->PC + 1);
			return ANA(&cpu->A, cpu->E, flags);
		}
		case 0xA4: { // ANA H
			cpu->PC = (word)(cpu->PC + 1);
			return ANA(&cpu->A, cpu->H, flags);
		}
		case 0xA5: { // ANA L
			cpu->PC = (word)(cpu->PC + 1);
			return ANA(&cpu->A, cpu->L, flags);
		}
		case 0xA6: { // ANA M
			ANA(&cpu->A, memRead(cpu, cpu->HL), flags);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0xA7: { // ANA A
			cpu->PC = (word)(cpu->PC + 1);
			return ANA(&cpu->A, cpu->A, flags);
		}
		case 0xA8: { // XRA B
			cpu->PC = (word)(cpu->PC + 1);
			return XRA(&cpu->A, cpu->B, flags);
		}
		case 0xA9: { // XRA C
			cpu->PC = (word)(cpu->PC + 1);
			return XRA(&cpu->A, cpu->C, flags);
		}
		case 0xAA: { // XRA D
			cpu->PC = (word)(cpu->PC + 1);
			return XRA(&cpu->A, cpu->D, flags);
		}
		case 0xAB: { // XRA E
			cpu->PC = (word)(cpu->PC + 1);
			return XRA(&cpu->A, cpu->E, flags);
		}
		case 0xAC: { // XRA H
			cpu->PC = (word)(cpu->PC + 1);
			return XRA(&cpu->A, cpu->H, flags);
		}
		case 0xAD: { // XRA L
			cpu->PC = (word)(cpu->PC + 1);
			return XRA(&cpu->A, cpu->L, flags);
		}
		case 0xAE: { // XRA M
			XRA(&cpu->A, memRead(cpu, cpu->HL), flags);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0xAF: { // XRA A
			cpu->PC = (word)(cpu->PC + 1);
			return XRA(&cpu->A, cpu->A, flags);
		}
		case 0xB0: { // ORA B
			cpu->PC = (word)(cpu->PC + 1);
			return ORA(&cpu->A, cpu->B, flags);
		}
		case 0xB1: { // ORA C
			cpu->PC = (word)(cpu->PC + 1);
			return ORA(&cpu->A, cpu->C, flags);
		}
		case 0xB2: { // ORA D
			cpu->PC = (word)(cpu->PC + 1);
			return ORA(&cpu->A, cpu->D, flags);
		}
		case 0xB3: { // ORA E
			cpu->PC = (word)(cpu->PC + 1);
			return ORA(&cpu->A, cpu->E, flags);
		}
		case 0xB4: { // ORA H
			cpu->PC = (word)(cpu->PC + 1);
			return ORA(&cpu->A, cpu->H, flags);
		}
		case 0xB5: { // ORA L
			cpu->PC = (word)(cpu->PC + 1);
			return ORA(&cpu->A, cpu->L, flags);
		}
		case 0xB6: { // ORA M
			ORA(&cpu->A, memRead(cpu, cpu->HL), flags);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0xB7: { // ORA A
			cpu->PC = (word)(cpu->PC + 1);
			return ORA(&cpu->A, cpu->A, flags);
		}
		case 0xB8: { // CMP B
			cpu->PC = (word)(cpu->PC + 1);
			return CMP(&cpu->A, cpu->B, flags);
		}
		case 0xB9: { // CMP C
			cpu->PC = (word)(cpu->PC + 1);
			return CMP(&cpu->A, cpu->C, flags);
		}
		case 0xBA: { // CMP D
			cpu->PC = (word)(cpu->PC + 1);
			return CMP(&cpu->A, cpu->D, flags);
		}
		case 0xBB: { // CMP E
			cpu->PC = (word)(cpu->PC + 1);
			return CMP(&cpu->A, cpu->E, flags);
		}
		case 0xBC: { // CMP H
			cpu->PC = (word)(cpu->PC + 1);
			return CMP(&cpu->A, cpu->H, flags);
		}
		case 0xBD: { // CMP L
			cpu->PC = (word)(cpu->PC + 1);
			return CMP(&cpu->A, cpu->L, flags);
		}
		case 0xBE: { // CMP M
			CMP(&cpu->A, memRead(cpu, cpu->HL), flags);
			cpu->PC = (word)(cpu->PC + 1);
			return 7;
		}
		case 0xBF: { // CMP A
			cpu->PC = (word)(cpu->PC + 1);
			return CMP(&cpu->A, cpu->A, flags);
		}
		case 0xC0: { // RNZ
			return RNZ(cpu);
		}
		case 0xC1: { // POP B
			cpu->PC = (word)(cpu->PC + 1);
			return POP(cpu, &cpu->B, &cpu->C);
		}
		case 0xC2: { // JNZ adr
			return JNZ(op1, op2, &cpu->PC, flags);
		}
		case 0xC3: // JMP adr
		case 0xCB: { // Undocumented JMP adr
			return JMP(op1, op2, &cpu->PC);
		}
		case 0xC4: { // CNZ adr
			return CNZ(cpu, op1, op2);
		}
		case 0xC5: { // PUSH B
			cpu->PC = (word)(cpu->PC + 1);
			return PUSH(cpu, cpu->B, cpu->C);
		}
		case 0xC6: { // ADI D8
			return ADI(op1, &cpu->A, &cpu->PC, flags);
		}
		case 0xC7: { // RST 0
			return RST(cpu);
		}
		case 0xC8: { // RZ
			return RZ(cpu);
		}
		case 0xC9: // RET
		case 0xD9: { // Undocumented RET
			return RET(cpu);
		}
		case 0xCA: { // JZ adr
			return JZ(op1, op2, &cpu->PC, flags);
		}
		case 0xCC: { // CZ adr
			return CZ(cpu, op1, op2);
		}
		case 0xCD: // CALL adr
		case 0xDD: // Undocumented CALL adr
		case 0xED: // Undocumented CALL adr
		case 0xFD: { // Undocumented CALL adr
#ifdef TESTING
			word target = (word)(((word)op2 << 8) | op1);
			if(target == 5) {
				if(cpu->C == 9) {
					word offset = cpu->DE;
					while(memRead(cpu, offset) != '$') {
						putchar((char)memRead(cpu, offset));
						offset = (word)(offset + 1);
					}
					fflush(stdout);
				} else if(cpu->C == 2) {
					putchar((char)cpu->E);
					fflush(stdout);
				}
				cpu->PC = (word)(cpu->PC + 3);
				return 17;
			}
			if(target == 0) {
				exit(EXIT_SUCCESS);
			}
#endif
			return CALL(cpu, op1, op2);
		}
		case 0xCE: { // ACI D8
			return ACI(op1, &cpu->A, &cpu->PC, flags);
		}
		case 0xCF: { // RST 1
			return RST1(cpu);
		}
		case 0xD0: { // RNC
			return RNC(cpu);
		}
		case 0xD1: { // POP D
			cpu->PC = (word)(cpu->PC + 1);
			return POP(cpu, &cpu->D, &cpu->E);
		}
		case 0xD2: { // JNC adr
			return JNC(op1, op2, &cpu->PC, flags);
		}
		case 0xD3: { // OUT D8
			handleOut(cpu, op1, cpu->A);
			cpu->PC = (word)(cpu->PC + 2);
			return 10;
		}
		case 0xD4: { // CNC adr
			return CNC(cpu, op1, op2);
		}
		case 0xD5: { // PUSH D
			cpu->PC = (word)(cpu->PC + 1);
			return PUSH(cpu, cpu->D, cpu->E);
		}
		case 0xD6: { // SUI D8
			return SUI(op1, &cpu->A, &cpu->PC, flags);
		}
		case 0xD7: { // RST 2
			return RST2(cpu);
		}
		case 0xD8: { // RC
			return RC(cpu);
		}
		case 0xDA: { // JC adr
			return JC(op1, op2, &cpu->PC, flags);
		}
		case 0xDB: { // IN D8
			cpu->A = handleIn(cpu, op1);
			cpu->PC = (word)(cpu->PC + 2);
			return 10;
		}
		case 0xDC: { // CC adr
			return CC(cpu, op1, op2);
		}
		case 0xDE: { // SBI D8
			return SBI(op1, &cpu->A, &cpu->PC, flags);
		}
		case 0xDF: { // RST 3
			return RST3(cpu);
		}
		case 0xE0: { // RPO
			return RPO(cpu);
		}
		case 0xE1: { // POP H
			cpu->PC = (word)(cpu->PC + 1);
			return POP(cpu, &cpu->H, &cpu->L);
		}
		case 0xE2: { // JPO adr
			return JPO(op1, op2, &cpu->PC, flags);
		}
		case 0xE3: { // XTHL
			cpu->PC = (word)(cpu->PC + 1);
			return XTHL(cpu);
		}
		case 0xE4: { // CPO adr
			return CPO(cpu, op1, op2);
		}
		case 0xE5: { // PUSH H
			cpu->PC = (word)(cpu->PC + 1);
			return PUSH(cpu, cpu->H, cpu->L);
		}
		case 0xE6: { // ANI D8
			return ANI(op1, &cpu->A, &cpu->PC, flags);
		}
		case 0xE7: { // RST 4
			return RST4(cpu);
		}
		case 0xE8: { // RPE
			return RPE(cpu);
		}
		case 0xE9: { // PCHL
			return PCHL(&cpu->HL, &cpu->PC);
		}
		case 0xEA: { // JPE adr
			return JPE(op1, op2, &cpu->PC, flags);
		}
		case 0xEB: { // XCHG
			cpu->PC = (word)(cpu->PC + 1);
			return XCHG(&cpu->HL, &cpu->DE);
		}
		case 0xEC: { // CPE adr
			return CPE(cpu, op1, op2);
		}
		case 0xEE: { // XRI D8
			return XRI(op1, &cpu->A, &cpu->PC, flags);
		}
		case 0xEF: { // RST 5
			return RST5(cpu);
		}
		case 0xF0: { // RP
			return RP(cpu);
		}
		case 0xF1: { // POP PSW
			cpu->PC = (word)(cpu->PC + 1);
			return POPPSW(cpu);
		}
		case 0xF2: { // JP adr
			return JP(op1, op2, &cpu->PC, flags);
		}
		case 0xF3: { // DI
			cpu->inte = false;
			cpu->eiPending = false;
			cpu->PC = (word)(cpu->PC + 1);
			return 4;
		}
		case 0xF4: { // CP adr
			return CP(cpu, op1, op2);
		}
		case 0xF5: { // PUSH PSW
			cpu->PC = (word)(cpu->PC + 1);
			return PUSHPSW(cpu);
		}
		case 0xF6: { // ORI D8
			return ORI(op1, &cpu->A, &cpu->PC, flags);
		}
		case 0xF7: { // RST 6
			return RST6(cpu);
		}
		case 0xF8: { // RM
			return RM(cpu);
		}
		case 0xF9: { // SPHL
			cpu->PC = (word)(cpu->PC + 1);
			return SPHL(&cpu->HL, &cpu->SP);
		}
		case 0xFA: { // JM adr
			return JM(op1, op2, &cpu->PC, flags);
		}
		case 0xFB: { // EI
			cpu->eiPending = true;
			cpu->PC = (word)(cpu->PC + 1);
			return 4;
		}
		case 0xFC: { // CM adr
			return CM(cpu, op1, op2);
		}
		case 0xFE: { // CPI D8
			return CPI(op1, &cpu->A, &cpu->PC, flags);
		}
		case 0xFF: { // RST 7
			return RST7(cpu);
		}
	}
	cpu->PC = (word)(cpu->PC + 1);
	return 4;
}
