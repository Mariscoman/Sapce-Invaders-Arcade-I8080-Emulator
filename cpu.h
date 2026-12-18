#ifndef CPU_H
#define CPU_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#define MEM_BYTES 65536
#define NUM_REGISTERS 7

#define ROM_START 0x0000
#define ROM_END 0x1FFF
#define RAM_START 0x2000
#define VRAM_START 0x2400
#define VRAM_END 0x3FFF
#define VRAM_AMOUNT (VRAM_END - VRAM_START + 1)
#define MIRROR_START 0x4000
#define MIRROR_END 0x5FFF

#define FREQUENCY 2000000

#define SCREEN_WIDTH 224
#define SCREEN_HEIGHT 256

typedef uint8_t byte;
typedef uint16_t word;

typedef struct Flags {
	byte z:1,	// Result is 0
		 s:1,	// Most significant bit is 1
		 p:1,	// Parity
		 cy:1,	// Carry
		 ac:1,	// Auxiliary carry
		 pad:3;
} Flags;

struct i8080 {
	byte MEMORY[MEM_BYTES];

	byte A;
	union {
		struct {
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
			byte B;
			byte C;
#else
			byte C;
			byte B;
#endif
		};
		word BC;
	};
	union {
		struct {
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
			byte D;
			byte E;
#else
			byte E;
			byte D;
#endif
		};
		word DE;
	};
	union {
		struct {
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
			byte H;
			byte L;
#else
			byte L;
			byte H;
#endif
		};
		word HL;
	};

	word SP;
	word PC;
	Flags flags;

	/* Interrupt and halt state */
	bool inte;
	bool eiPending;
	bool halted;

	/* Space Invaders arcade I/O and 16-bit barrel shift register */
	byte port0;
	byte port1;
	byte port2;
	byte prevPort3;
	byte prevPort5;
	byte lastSound1;
	byte lastSound2;
	bool ufoLoop;
	byte shiftOffset;
	word shiftReg;
};

struct i8080* initI8080(void);
void destroyI8080(struct i8080 *cpu);

byte memRead(const struct i8080 *cpu, word addr);
void memWrite(struct i8080 *cpu, word addr, byte value);

byte handleIn(struct i8080 *cpu, byte port);
void handleOut(struct i8080 *cpu, byte port, byte value);

uint8_t interruptI8080(struct i8080 *cpu, byte rstNum);

int loadROM(struct i8080 *cpu);
int emulateInstruction(struct i8080 *cpu);

void getPixelArray(struct i8080 *cpu, byte *pixels);

#ifdef TESTING
int loadTests(struct i8080 *cpu);
#endif

#endif
