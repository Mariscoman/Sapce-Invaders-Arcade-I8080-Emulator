#ifndef CPU_OPERATIONS_H
#define CPU_OPERATIONS_H

#include "cpu.h"

uint8_t LXI(byte op1, byte op2, byte *high, byte *low, word *PC);
uint8_t LXISP(byte op1, byte op2, word *SP, word *PC);
uint8_t INR(byte *v, Flags *flags);
uint8_t DCR(byte *v, Flags *flags);
uint8_t DAD(word *HL, word *reg, Flags *flags);
uint8_t ADD(byte *A, byte other, Flags *flags);
uint8_t ADC(byte *A, byte other, Flags *flags);
uint8_t ADI(byte op1, byte *A, word *PC, Flags *flags);
uint8_t ACI(byte op1, byte *A, word *PC, Flags *flags);
uint8_t SUB(byte *A, byte other, Flags *flags);
uint8_t SBB(byte *A, byte other, Flags *flags);
uint8_t SUI(byte op1, byte *A, word *PC, Flags *flags);
uint8_t SBI(byte op1, byte *A, word *PC, Flags *flags);
uint8_t ANA(byte *A, byte other, Flags *flags);
uint8_t ANI(byte op1, byte *A, word *PC, Flags *flags);
uint8_t XRA(byte *A, byte other, Flags *flags);
uint8_t XRI(byte op1, byte *A, word *PC, Flags *flags);
uint8_t ORA(byte *A, byte other, Flags *flags);
uint8_t ORI(byte op1, byte *A, word *PC, Flags *flags);
uint8_t CMP(byte *A, byte other, Flags *flags);
uint8_t CPI(byte op1, byte *A, word *PC, Flags *flags);
uint8_t DAA(byte *A, Flags *flags);
uint8_t RLC(byte *reg, Flags *flags);
uint8_t RRC(byte *reg, Flags *flags);
uint8_t RAL(byte *reg, Flags *flags);
uint8_t RAR(byte *reg, Flags *flags);

uint8_t SHLD(struct i8080 *cpu, byte op1, byte op2);
uint8_t LHLD(struct i8080 *cpu, byte op1, byte op2);
uint8_t LDA(struct i8080 *cpu, byte op1, byte op2);
uint8_t XTHL(struct i8080 *cpu);
uint8_t XCHG(word *HL, word *DE);
uint8_t PCHL(word *HL, word *PC);
uint8_t SPHL(word *HL, word *SP);
uint8_t POP(struct i8080 *cpu, byte *high, byte *low);
uint8_t POPPSW(struct i8080 *cpu);
uint8_t PUSH(struct i8080 *cpu, byte high, byte low);
uint8_t PUSHPSW(struct i8080 *cpu);

uint8_t JMP(byte op1, byte op2, word *PC);
uint8_t JZ(byte op1, byte op2, word *PC, Flags *flags);
uint8_t JNZ(byte op1, byte op2, word *PC, Flags *flags);
uint8_t JNC(byte op1, byte op2, word *PC, Flags *flags);
uint8_t JC(byte op1, byte op2, word *PC, Flags *flags);
uint8_t JPO(byte op1, byte op2, word *PC, Flags *flags);
uint8_t JPE(byte op1, byte op2, word *PC, Flags *flags);
uint8_t JP(byte op1, byte op2, word *PC, Flags *flags);
uint8_t JM(byte op1, byte op2, word *PC, Flags *flags);

uint8_t RET(struct i8080 *cpu);
uint8_t RNZ(struct i8080 *cpu);
uint8_t RZ(struct i8080 *cpu);
uint8_t RNC(struct i8080 *cpu);
uint8_t RC(struct i8080 *cpu);
uint8_t RPO(struct i8080 *cpu);
uint8_t RPE(struct i8080 *cpu);
uint8_t RP(struct i8080 *cpu);
uint8_t RM(struct i8080 *cpu);

uint8_t CALL(struct i8080 *cpu, byte op1, byte op2);
uint8_t CNZ(struct i8080 *cpu, byte op1, byte op2);
uint8_t CZ(struct i8080 *cpu, byte op1, byte op2);
uint8_t CNC(struct i8080 *cpu, byte op1, byte op2);
uint8_t CC(struct i8080 *cpu, byte op1, byte op2);
uint8_t CPO(struct i8080 *cpu, byte op1, byte op2);
uint8_t CPE(struct i8080 *cpu, byte op1, byte op2);
uint8_t CM(struct i8080 *cpu, byte op1, byte op2);
uint8_t CP(struct i8080 *cpu, byte op1, byte op2);

uint8_t RST(struct i8080 *cpu);
uint8_t RST1(struct i8080 *cpu);
uint8_t RST2(struct i8080 *cpu);
uint8_t RST3(struct i8080 *cpu);
uint8_t RST4(struct i8080 *cpu);
uint8_t RST5(struct i8080 *cpu);
uint8_t RST6(struct i8080 *cpu);
uint8_t RST7(struct i8080 *cpu);

#endif
