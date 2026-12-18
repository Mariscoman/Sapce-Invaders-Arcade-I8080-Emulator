#define CPU_C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "opcode.h"
#include "cpu.h"

/* ROM positions (inclusive) */
#define H_START 0x0000
#define H_END 0x07FF
#define G_START 0x0800
#define G_END 0x0FFF
#define F_START 0x1000
#define F_END 0x17FF
#define E_START 0x1800
#define E_END 0x1FFF

#define TEST_LOAD_ADDR 0x0100

static const char *FILE_ROUTE = "./rom/invaders.";

struct i8080* initI8080(void) {
	struct i8080 *cpu;
	if((cpu = malloc(sizeof(struct i8080))) == NULL) return NULL;
	memset(cpu, 0, sizeof(struct i8080));
	/* Space Invaders arcade default port wiring: port 0 bits 1-3 set, port 1 bit 3 always 1 */
	cpu->port0 = 0x0E;
	cpu->port1 = 0x08;
	cpu->port2 = 0x00;
	return cpu;
}

void destroyI8080(struct i8080 *cpu) {
	free(cpu);
}

static word mapAddress(word addr) {
#ifndef TESTING
	if(addr >= MIRROR_START && addr <= MIRROR_END) {
		return (word)(addr - (MIRROR_START - RAM_START));
	}
#endif
	return addr;
}

byte memRead(const struct i8080 *cpu, word addr) {
	return cpu->MEMORY[mapAddress(addr)];
}

void memWrite(struct i8080 *cpu, word addr, byte value) {
#ifndef TESTING
	/* Protect Space Invaders ROM (0x0000-0x1FFF) from writes */
	if(addr <= ROM_END) {
		return;
	}
#endif
	cpu->MEMORY[mapAddress(addr)] = value;
}

byte handleIn(struct i8080 *cpu, byte port) {
	switch(port) {
		case 0:
			return cpu->port0;
		case 1:
			return (byte)(cpu->port1 | 0x08);
		case 2:
			return cpu->port2;
		case 3:
			return (byte)((cpu->shiftReg >> (8 - cpu->shiftOffset)) & 0xFF);
		default:
			return 0x00;
	}
}

void handleOut(struct i8080 *cpu, byte port, byte value) {
	switch(port) {
		case 2:
			cpu->shiftOffset = value & 0x07;
			break;
		case 3: {
			/* Edge-triggered discrete sound cues; bit 0 (UFO) is level-triggered loop */
			byte rising = (byte)(value & (byte)(~cpu->prevPort3));
			cpu->lastSound1 = rising;
			cpu->ufoLoop = (value & 0x01) != 0;
			cpu->prevPort3 = value;
			break;
		}
		case 4:
			cpu->shiftReg = (word)(((word)value << 8) | (cpu->shiftReg >> 8));
			break;
		case 5: {
			/* Edge-triggered discrete sound bank 2 */
			byte rising = (byte)(value & (byte)(~cpu->prevPort5));
			cpu->lastSound2 = rising;
			cpu->prevPort5 = value;
			break;
		}
		case 6:
			/* Watchdog timer reset (no-op in emulator) */
			break;
		default:
			break;
	}
}

uint8_t interruptI8080(struct i8080 *cpu, byte rstNum) {
	if(!cpu->inte) {
		return 0;
	}
	cpu->inte = false;
	cpu->eiPending = false;
	cpu->halted = false;

	cpu->SP--;
	memWrite(cpu, cpu->SP, (byte)((cpu->PC >> 8) & 0xFF));
	cpu->SP--;
	memWrite(cpu, cpu->SP, (byte)(cpu->PC & 0xFF));
	cpu->PC = (word)(rstNum * 8);
	return 11;
}

static int readFile(struct i8080 *cpu, const char *fileRoute, int memStart, int memEnd) {
	FILE *file;
	if((file = fopen(fileRoute, "rb")) == NULL) {
		fprintf(stderr, "Error al abrir %s\n", fileRoute);
		return EXIT_FAILURE;
	}

	/* Measure file */
	if(fseek(file, 0, SEEK_END) != 0) {
		fprintf(stderr, "Error al medir %s\n", fileRoute);
		perror("");
		fclose(file);
		return EXIT_FAILURE;
	}
	long rawSize = ftell(file);
	if(rawSize < 0) {
		fprintf(stderr, "Error: al leer el tamaño de %s\n", fileRoute);
		fclose(file);
		return EXIT_FAILURE;
	}
	rewind(file);

	size_t fileSize = (size_t)rawSize;
	size_t maxMemoryAvailable = (size_t)(memEnd - memStart + 1);
	if(fileSize > maxMemoryAvailable) {
		fprintf(stderr, "Error: %s supera la memoria disponible\n", fileRoute);
		fclose(file);
		return EXIT_FAILURE;
	}

	/* Copy file to cpu memory */
	size_t bytesRead = fread(&cpu->MEMORY[memStart], sizeof(cpu->MEMORY[0]), maxMemoryAvailable, file);
	fclose(file);
	if(bytesRead != fileSize) {
		fprintf(stderr, "Error: No se pudo leer %s por completo\n", fileRoute);
		return EXIT_FAILURE;
	}
	return EXIT_SUCCESS;
}

int loadROM(struct i8080 *cpu) {
	/* Reserve space for base path + 1-char suffix + null terminator */
	size_t routeLength = strlen(FILE_ROUTE) + 2;
	char *fileRoute = malloc(routeLength);
	if(fileRoute == NULL) {
		fprintf(stderr, "Error: Could not allocate ROM path buffer\n");
		return EXIT_FAILURE;
	}
	strcpy(fileRoute, FILE_ROUTE);
	fileRoute[routeLength - 1] = '\0';

	int status = EXIT_FAILURE;
	static const struct {
		char suffix;
		int start;
		int end;
	} banks[] = {
		{ 'h', H_START, H_END },
		{ 'g', G_START, G_END },
		{ 'f', F_START, F_END },
		{ 'e', E_START, E_END },
	};

	status = EXIT_SUCCESS;
	for(size_t i = 0; i < sizeof(banks) / sizeof(banks[0]); i++) {
		fileRoute[routeLength - 2] = banks[i].suffix;
		if(readFile(cpu, fileRoute, banks[i].start, banks[i].end) != 0) {
			status = EXIT_FAILURE;
			break;
		}
	}

	free(fileRoute);
	return status;
}

#ifdef TESTING
static const char *TEST_ROUTE = "./tests/cpudiag.bin";

int loadTests(struct i8080 *cpu) {
	int status = readFile(cpu, TEST_ROUTE, TEST_LOAD_ADDR, MEM_BYTES - 1);
	if(status == EXIT_SUCCESS) {
		cpu->PC = TEST_LOAD_ADDR;
		/* Halt on CP/M warm boot at 0x0000 */
		cpu->MEMORY[0x0000] = 0x76;
		/* Return from CALL 5 if not intercepted */
		cpu->MEMORY[0x0005] = 0xC9;
	} else {
		printf("Couldn't load tests\n");
	}
	return status;
}
#endif

int emulateInstruction(struct i8080 *cpu) {
	if(cpu->halted) {
		return 4;
	}
	bool enableInterruptsAfter = cpu->eiPending;
	cpu->eiPending = false;

	uint8_t cycles = runOpcode(cpu);

	if(enableInterruptsAfter) {
		cpu->inte = true;
	}
	return cycles;
}

void getPixelArray(struct i8080 *cpu, uint8_t *pixels) {
	const byte *cpuVRAM = &cpu->MEMORY[VRAM_START];
	static const int bytesPercolumn = SCREEN_HEIGHT / 8;

	/* VRAM stores scanlines rotated 90 degrees counter-clockwise relative to the portrait CRT */
	for(int i = 0; i < SCREEN_WIDTH; i++) {
		/* Each VRAM column contains 32 bytes with a pixel per bit */
		for(int j = 0; j < bytesPercolumn; j++) {
			int ramIdx = i * bytesPercolumn + j;

			for(int b = 0; b < 8; b++) {
				int pixelYCoord = (SCREEN_HEIGHT - 1 - (j * 8 + b));
				pixels[pixelYCoord * SCREEN_WIDTH + i] = (cpuVRAM[ramIdx] >> b) & 0x01;
			}
		}
	}
}
