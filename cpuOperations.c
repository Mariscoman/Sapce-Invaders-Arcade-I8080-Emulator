#define CPU_OPERATIONS_C

#include <stdbool.h>

#include "cpuOperations.h"

static bool parity(byte val) {
	val ^= val >> 4;
	val ^= val >> 2;
	val ^= val >> 1;
	return !(val & 1);
}

static byte packPSW(const Flags *flags) {
	/* I8080 PSW layout: S Z 0 AC 0 P 1 CY */
	return (byte)(
		(flags->s << 7) |
		(flags->z << 6) |
		(flags->ac << 4) |
		(flags->p << 2) |
		0x02 |
		flags->cy
	);
}

static void unpackPSW(byte psw, Flags *flags) {
	flags->s = (psw >> 7) & 0x01;
	flags->z = (psw >> 6) & 0x01;
	flags->ac = (psw >> 4) & 0x01;
	flags->p = (psw >> 2) & 0x01;
	flags->cy = psw & 0x01;
}

uint8_t LXI(byte op1, byte op2, byte *high, byte *low, word *PC) {
	*high = op2;
	*low = op1;
	*PC = (word)(*PC + 3);
	return 10;
}

uint8_t LXISP(byte op1, byte op2, word *SP, word *PC) {
	*SP = (word)(((word)op2 << 8) | op1);
	*PC = (word)(*PC + 3);
	return 10;
}

uint8_t INR(byte *v, Flags *flags) {
	byte tmp = (byte)(*v + 1);
	*v = tmp;
	flags->z = (tmp == 0);
	flags->s = (tmp & 0x80) != 0;
	flags->p = parity(tmp);
	flags->ac = (tmp & 0x0F) == 0;
	return 5;
}

uint8_t DCR(byte *v, Flags *flags) {
	byte tmp = (byte)(*v - 1);
	*v = tmp;
	flags->z = (tmp == 0);
	flags->s = (tmp & 0x80) != 0;
	flags->p = parity(tmp);
	flags->ac = (tmp & 0x0F) != 0x0F;
	return 5;
}

uint8_t DAD(word *HL, word *reg, Flags *flags) {
	uint32_t add = (uint32_t)(*HL) + (uint32_t)(*reg);
	flags->cy = add > UINT16_MAX;
	*HL = (word)add;
	return 10;
}

uint8_t ADD(byte *A, byte other, Flags *flags) {
	word add = (word)(*A + other);
	byte res = (byte)(add & 0xFF);

	flags->z = (res == 0);
	flags->s = (res & 0x80) != 0;
	flags->p = parity(res);
	flags->cy = add > UINT8_MAX;
	flags->ac = ((add ^ *A ^ other) & 0x10) != 0;
	*A = res;
	return 4;
}

uint8_t ADC(byte *A, byte other, Flags *flags) {
	word add = (word)(*A + other + flags->cy);
	byte res = (byte)(add & 0xFF);

	flags->z = (res == 0);
	flags->s = (res & 0x80) != 0;
	flags->p = parity(res);
	flags->cy = add > UINT8_MAX;
	flags->ac = ((add ^ *A ^ other) & 0x10) != 0;
	*A = res;
	return 4;
}

uint8_t ADI(byte op1, byte *A, word *PC, Flags *flags) {
	ADD(A, op1, flags);
	*PC = (word)(*PC + 2);
	return 7;
}

uint8_t ACI(byte op1, byte *A, word *PC, Flags *flags) {
	ADC(A, op1, flags);
	*PC = (word)(*PC + 2);
	return 7;
}

uint8_t SUB(byte *A, byte other, Flags *flags) {
	word sub = (word)(*A - other);
	byte res = (byte)(sub & 0xFF);

	flags->z = (res == 0);
	flags->s = (res & 0x80) != 0;
	flags->p = parity(res);
	flags->cy = *A < other;
	flags->ac = (~(sub ^ *A ^ other) & 0x10) != 0;
	*A = res;
	return 4;
}

uint8_t SBB(byte *A, byte other, Flags *flags) {
	word sub = (word)(*A - other - flags->cy);
	byte res = (byte)(sub & 0xFF);

	flags->z = (res == 0);
	flags->s = (res & 0x80) != 0;
	flags->p = parity(res);
	flags->cy = sub > UINT8_MAX;
	flags->ac = (~(sub ^ *A ^ other) & 0x10) != 0;
	*A = res;
	return 4;
}

uint8_t SUI(byte op1, byte *A, word *PC, Flags *flags) {
	SUB(A, op1, flags);
	*PC = (word)(*PC + 2);
	return 7;
}

uint8_t SBI(byte op1, byte *A, word *PC, Flags *flags) {
	SBB(A, op1, flags);
	*PC = (word)(*PC + 2);
	return 7;
}

uint8_t ANA(byte *A, byte other, Flags *flags) {
	byte res = (byte)(*A & other);

	flags->z = (res == 0);
	flags->s = (res & 0x80) != 0;
	flags->p = parity(res);
	flags->cy = 0;
	flags->ac = ((*A | other) & 0x08) != 0;
	*A = res;
	return 4;
}

uint8_t ANI(byte op1, byte *A, word *PC, Flags *flags) {
	ANA(A, op1, flags);
	*PC = (word)(*PC + 2);
	return 7;
}

uint8_t XRA(byte *A, byte other, Flags *flags) {
	byte res = (byte)(*A ^ other);

	flags->z = (res == 0);
	flags->s = (res & 0x80) != 0;
	flags->p = parity(res);
	flags->cy = 0;
	flags->ac = 0;
	*A = res;
	return 4;
}

uint8_t XRI(byte op1, byte *A, word *PC, Flags *flags) {
	XRA(A, op1, flags);
	*PC = (word)(*PC + 2);
	return 7;
}

uint8_t ORA(byte *A, byte other, Flags *flags) {
	byte res = (byte)(*A | other);

	flags->z = (res == 0);
	flags->s = (res & 0x80) != 0;
	flags->p = parity(res);
	flags->cy = 0;
	flags->ac = 0;
	*A = res;
	return 4;
}

uint8_t ORI(byte op1, byte *A, word *PC, Flags *flags) {
	ORA(A, op1, flags);
	*PC = (word)(*PC + 2);
	return 7;
}

uint8_t CMP(byte *A, byte other, Flags *flags) {
	word sub = (word)(*A - other);
	byte res = (byte)(sub & 0xFF);

	flags->z = (res == 0);
	flags->s = (res & 0x80) != 0;
	flags->p = parity(res);
	flags->cy = *A < other;
	flags->ac = (~(sub ^ *A ^ other) & 0x10) != 0;
	return 4;
}

uint8_t CPI(byte op1, byte *A, word *PC, Flags *flags) {
	CMP(A, op1, flags);
	*PC = (word)(*PC + 2);
	return 7;
}

uint8_t DAA(byte *A, Flags *flags) {
	byte correction = 0;
	byte cy = flags->cy;
	byte lsb = *A & 0x0F;
	byte msb = *A >> 4;

	if(flags->ac || lsb > 9) {
		correction = (byte)(correction + 0x06);
	}
	if(flags->cy || msb > 9 || (msb >= 9 && lsb > 9)) {
		correction = (byte)(correction + 0x60);
		cy = 1;
	}

	ADD(A, correction, flags);
	flags->cy = cy;
	return 4;
}

uint8_t RLC(byte *reg, Flags *flags) {
	byte b7 = (*reg >> 7) & 0x01;
	*reg = (byte)((*reg << 1) | b7);
	flags->cy = b7;
	return 4;
}

uint8_t RRC(byte *reg, Flags *flags) {
	byte b0 = *reg & 0x01;
	*reg = (byte)((*reg >> 1) | (b0 << 7));
	flags->cy = b0;
	return 4;
}

uint8_t RAL(byte *reg, Flags *flags) {
	byte b7 = (*reg >> 7) & 0x01;
	*reg = (byte)((*reg << 1) | flags->cy);
	flags->cy = b7;
	return 4;
}

uint8_t RAR(byte *reg, Flags *flags) {
	byte oldCy = (byte)(flags->cy << 7);
	flags->cy = *reg & 0x01;
	*reg = (byte)((*reg >> 1) | oldCy);
	return 4;
}

uint8_t SHLD(struct i8080 *cpu, byte op1, byte op2) {
	word adr = (word)(((word)op2 << 8) | op1);
	memWrite(cpu, adr, cpu->L);
	memWrite(cpu, (word)(adr + 1), cpu->H);
	cpu->PC = (word)(cpu->PC + 3);
	return 16;
}

uint8_t LHLD(struct i8080 *cpu, byte op1, byte op2) {
	word adr = (word)(((word)op2 << 8) | op1);
	cpu->L = memRead(cpu, adr);
	cpu->H = memRead(cpu, (word)(adr + 1));
	cpu->PC = (word)(cpu->PC + 3);
	return 16;
}

uint8_t LDA(struct i8080 *cpu, byte op1, byte op2) {
	word adr = (word)(((word)op2 << 8) | op1);
	cpu->A = memRead(cpu, adr);
	cpu->PC = (word)(cpu->PC + 3);
	return 13;
}

uint8_t XTHL(struct i8080 *cpu) {
	byte tmp = memRead(cpu, cpu->SP);
	memWrite(cpu, cpu->SP, cpu->L);
	cpu->L = tmp;

	word spHigh = (word)(cpu->SP + 1);
	tmp = memRead(cpu, spHigh);
	memWrite(cpu, spHigh, cpu->H);
	cpu->H = tmp;
	return 18;
}

uint8_t XCHG(word *HL, word *DE) {
	word temp = *HL;
	*HL = *DE;
	*DE = temp;
	return 4;
}

uint8_t PCHL(word *HL, word *PC) {
	*PC = *HL;
	return 5;
}

uint8_t SPHL(word *HL, word *SP) {
	*SP = *HL;
	return 5;
}

uint8_t POP(struct i8080 *cpu, byte *high, byte *low) {
	*low = memRead(cpu, cpu->SP);
	*high = memRead(cpu, (word)(cpu->SP + 1));
	cpu->SP = (word)(cpu->SP + 2);
	return 10;
}

uint8_t POPPSW(struct i8080 *cpu) {
	unpackPSW(memRead(cpu, cpu->SP), &cpu->flags);
	cpu->A = memRead(cpu, (word)(cpu->SP + 1));
	cpu->SP = (word)(cpu->SP + 2);
	return 10;
}

uint8_t PUSH(struct i8080 *cpu, byte high, byte low) {
	memWrite(cpu, (word)(cpu->SP - 1), high);
	memWrite(cpu, (word)(cpu->SP - 2), low);
	cpu->SP = (word)(cpu->SP - 2);
	return 11;
}

uint8_t PUSHPSW(struct i8080 *cpu) {
	memWrite(cpu, (word)(cpu->SP - 1), cpu->A);
	memWrite(cpu, (word)(cpu->SP - 2), packPSW(&cpu->flags));
	cpu->SP = (word)(cpu->SP - 2);
	return 11;
}

uint8_t JMP(byte op1, byte op2, word *PC) {
	*PC = (word)(((word)op2 << 8) | op1);
	return 10;
}

uint8_t JZ(byte op1, byte op2, word *PC, Flags *flags) {
	if(flags->z) {
		return JMP(op1, op2, PC);
	}
	*PC = (word)(*PC + 3);
	return 10;
}

uint8_t JNZ(byte op1, byte op2, word *PC, Flags *flags) {
	if(!flags->z) {
		return JMP(op1, op2, PC);
	}
	*PC = (word)(*PC + 3);
	return 10;
}

uint8_t JNC(byte op1, byte op2, word *PC, Flags *flags) {
	if(!flags->cy) {
		return JMP(op1, op2, PC);
	}
	*PC = (word)(*PC + 3);
	return 10;
}

uint8_t JC(byte op1, byte op2, word *PC, Flags *flags) {
	if(flags->cy) {
		return JMP(op1, op2, PC);
	}
	*PC = (word)(*PC + 3);
	return 10;
}

uint8_t JPO(byte op1, byte op2, word *PC, Flags *flags) {
	if(!flags->p) {
		return JMP(op1, op2, PC);
	}
	*PC = (word)(*PC + 3);
	return 10;
}

uint8_t JPE(byte op1, byte op2, word *PC, Flags *flags) {
	if(flags->p) {
		return JMP(op1, op2, PC);
	}
	*PC = (word)(*PC + 3);
	return 10;
}

uint8_t JP(byte op1, byte op2, word *PC, Flags *flags) {
	if(!flags->s) {
		return JMP(op1, op2, PC);
	}
	*PC = (word)(*PC + 3);
	return 10;
}

uint8_t JM(byte op1, byte op2, word *PC, Flags *flags) {
	if(flags->s) {
		return JMP(op1, op2, PC);
	}
	*PC = (word)(*PC + 3);
	return 10;
}

uint8_t RET(struct i8080 *cpu) {
	byte low = memRead(cpu, cpu->SP);
	byte high = memRead(cpu, (word)(cpu->SP + 1));
	cpu->PC = (word)(((word)high << 8) | low);
	cpu->SP = (word)(cpu->SP + 2);
	return 10;
}

uint8_t RNZ(struct i8080 *cpu) {
	if(!cpu->flags.z) {
		return (uint8_t)(RET(cpu) + 1);
	}
	cpu->PC = (word)(cpu->PC + 1);
	return 5;
}

uint8_t RZ(struct i8080 *cpu) {
	if(cpu->flags.z) {
		return (uint8_t)(RET(cpu) + 1);
	}
	cpu->PC = (word)(cpu->PC + 1);
	return 5;
}

uint8_t RNC(struct i8080 *cpu) {
	if(!cpu->flags.cy) {
		return (uint8_t)(RET(cpu) + 1);
	}
	cpu->PC = (word)(cpu->PC + 1);
	return 5;
}

uint8_t RC(struct i8080 *cpu) {
	if(cpu->flags.cy) {
		return (uint8_t)(RET(cpu) + 1);
	}
	cpu->PC = (word)(cpu->PC + 1);
	return 5;
}

uint8_t RPO(struct i8080 *cpu) {
	if(!cpu->flags.p) {
		return (uint8_t)(RET(cpu) + 1);
	}
	cpu->PC = (word)(cpu->PC + 1);
	return 5;
}

uint8_t RPE(struct i8080 *cpu) {
	if(cpu->flags.p) {
		return (uint8_t)(RET(cpu) + 1);
	}
	cpu->PC = (word)(cpu->PC + 1);
	return 5;
}

uint8_t RP(struct i8080 *cpu) {
	if(!cpu->flags.s) {
		return (uint8_t)(RET(cpu) + 1);
	}
	cpu->PC = (word)(cpu->PC + 1);
	return 5;
}

uint8_t RM(struct i8080 *cpu) {
	if(cpu->flags.s) {
		return (uint8_t)(RET(cpu) + 1);
	}
	cpu->PC = (word)(cpu->PC + 1);
	return 5;
}

uint8_t CALL(struct i8080 *cpu, byte op1, byte op2) {
	word retAdr = (word)(cpu->PC + 3);
	memWrite(cpu, (word)(cpu->SP - 1), (byte)((retAdr >> 8) & 0xFF));
	memWrite(cpu, (word)(cpu->SP - 2), (byte)(retAdr & 0xFF));
	cpu->SP = (word)(cpu->SP - 2);
	cpu->PC = (word)(((word)op2 << 8) | op1);
	return 17;
}

uint8_t CNZ(struct i8080 *cpu, byte op1, byte op2) {
	if(!cpu->flags.z) {
		return CALL(cpu, op1, op2);
	}
	cpu->PC = (word)(cpu->PC + 3);
	return 11;
}

uint8_t CZ(struct i8080 *cpu, byte op1, byte op2) {
	if(cpu->flags.z) {
		return CALL(cpu, op1, op2);
	}
	cpu->PC = (word)(cpu->PC + 3);
	return 11;
}

uint8_t CNC(struct i8080 *cpu, byte op1, byte op2) {
	if(!cpu->flags.cy) {
		return CALL(cpu, op1, op2);
	}
	cpu->PC = (word)(cpu->PC + 3);
	return 11;
}

uint8_t CC(struct i8080 *cpu, byte op1, byte op2) {
	if(cpu->flags.cy) {
		return CALL(cpu, op1, op2);
	}
	cpu->PC = (word)(cpu->PC + 3);
	return 11;
}

uint8_t CPO(struct i8080 *cpu, byte op1, byte op2) {
	if(!cpu->flags.p) {
		return CALL(cpu, op1, op2);
	}
	cpu->PC = (word)(cpu->PC + 3);
	return 11;
}

uint8_t CPE(struct i8080 *cpu, byte op1, byte op2) {
	if(cpu->flags.p) {
		return CALL(cpu, op1, op2);
	}
	cpu->PC = (word)(cpu->PC + 3);
	return 11;
}

uint8_t CP(struct i8080 *cpu, byte op1, byte op2) {
	if(!cpu->flags.s) {
		return CALL(cpu, op1, op2);
	}
	cpu->PC = (word)(cpu->PC + 3);
	return 11;
}

uint8_t CM(struct i8080 *cpu, byte op1, byte op2) {
	if(cpu->flags.s) {
		return CALL(cpu, op1, op2);
	}
	cpu->PC = (word)(cpu->PC + 3);
	return 11;
}

static uint8_t rst(struct i8080 *cpu, byte dir) {
	word retAdr = (word)(cpu->PC + 1);
	memWrite(cpu, (word)(cpu->SP - 1), (byte)((retAdr >> 8) & 0xFF));
	memWrite(cpu, (word)(cpu->SP - 2), (byte)(retAdr & 0xFF));
	cpu->SP = (word)(cpu->SP - 2);
	cpu->PC = dir;
	return 11;
}

uint8_t RST(struct i8080 *cpu) {
	return rst(cpu, 0x00);
}

uint8_t RST1(struct i8080 *cpu) {
	return rst(cpu, 0x08);
}

uint8_t RST2(struct i8080 *cpu) {
	return rst(cpu, 0x10);
}

uint8_t RST3(struct i8080 *cpu) {
	return rst(cpu, 0x18);
}

uint8_t RST4(struct i8080 *cpu) {
	return rst(cpu, 0x20);
}

uint8_t RST5(struct i8080 *cpu) {
	return rst(cpu, 0x28);
}

uint8_t RST6(struct i8080 *cpu) {
	return rst(cpu, 0x30);
}

uint8_t RST7(struct i8080 *cpu) {
	return rst(cpu, 0x38);
}
