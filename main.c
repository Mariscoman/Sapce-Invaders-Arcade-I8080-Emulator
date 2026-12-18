#include <SDL2/SDL.h>

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "cpu.h"
#include "window.h"

#ifndef TESTING
static const uint32_t TARGET_FPS = 60;
static const uint32_t CYCLES_PER_FRAME = (FREQUENCY / TARGET_FPS);
static const uint32_t HALF_FRAME_CYCLES = (CYCLES_PER_FRAME / 2);
#endif

static int load(struct i8080 *CPU) {
	return
#ifdef TESTING
	loadTests(CPU);
#else
	loadROM(CPU);
#endif
}

#ifndef TESTING
static void handleKeyEvent(struct i8080 *CPU, SDL_Keycode key, bool pressed) {
	byte *port = NULL;
	byte mask = 0;

	switch(key) {
		case SDLK_c:      port = &CPU->port1; mask = 0x01; break; // Coin / Credit
		case SDLK_2:      port = &CPU->port1; mask = 0x02; break; // 2P Start
		case SDLK_1:
		case SDLK_RETURN: port = &CPU->port1; mask = 0x04; break; // 1P Start
		case SDLK_SPACE:  port = &CPU->port1; mask = 0x10; break; // 1P Fire
		case SDLK_LEFT:
		case SDLK_a:      port = &CPU->port1; mask = 0x20; break; // 1P Left
		case SDLK_RIGHT:
		case SDLK_d:      port = &CPU->port1; mask = 0x40; break; // 1P Right
		case SDLK_t:      port = &CPU->port2; mask = 0x04; break; // Tilt
		case SDLK_w:      port = &CPU->port2; mask = 0x10; break; // 2P Fire
		case SDLK_j:      port = &CPU->port2; mask = 0x20; break; // 2P Left
		case SDLK_l:      port = &CPU->port2; mask = 0x40; break; // 2P Right
		default:
			return;
	}

	if(pressed) {
		*port |= mask;
	} else {
		*port &= (byte)(~mask);
	}
	/* Port 1 bit 3 is always tied high on arcade hardware */
	CPU->port1 |= 0x08;
}
#endif

int main(int argc, char *argv[]) {
	(void)argc;
	(void)argv;

	struct i8080 *CPU = initI8080();
	if(CPU == NULL) {
		fprintf(stderr, "Could not initialize CPU\n");
		exit(EXIT_FAILURE);
	}

	if(load(CPU) != 0) {
		destroyI8080(CPU);
		exit(EXIT_FAILURE);
	}

#ifdef TESTING
	/* Headless execution mode for CPU diagnostic ROMs */
	while(!CPU->halted) {
		emulateInstruction(CPU);
	}
	destroyI8080(CPU);
	printf("\n");
	return EXIT_SUCCESS;
#else
	initSDL();
	struct Display *display = initDisplay(SCREEN_WIDTH, SCREEN_HEIGHT);
	if(display == NULL) {
		destroyI8080(CPU);
		SDL_Quit();
		exit(EXIT_FAILURE);
	}

	uint8_t *pixels = malloc((size_t)SCREEN_WIDTH * (size_t)SCREEN_HEIGHT);
	if(pixels == NULL) {
		fprintf(stderr, "Could not initialize pixel array\n");
		destroyDisplay(display);
		destroyI8080(CPU);
		SDL_Quit();
		exit(EXIT_FAILURE);
	}

	const uint64_t perfFreq = SDL_GetPerformanceFrequency();
	const uint64_t targetFrameTicks = perfFreq / TARGET_FPS;

	bool running = true;
	uint32_t currCycles = 0;
	while(running) {
		uint64_t frameStart = SDL_GetPerformanceCounter();

		SDL_Event event;
		while(SDL_PollEvent(&event)) {
			if(event.type == SDL_QUIT) {
				running = false;
			} else if(event.type == SDL_KEYDOWN) {
				handleKeyEvent(CPU, event.key.keysym.sym, true);
			} else if(event.type == SDL_KEYUP) {
				handleKeyEvent(CPU, event.key.keysym.sym, false);
			}
		}

		/* First half-frame leading up to mid-screen interrupt (RST 1) */
		while(currCycles < HALF_FRAME_CYCLES) {
			currCycles += (uint32_t)emulateInstruction(CPU);
		}
		currCycles += interruptI8080(CPU, 1);

		/* Second half-frame leading up to vertical blank interrupt (RST 2) */
		while(currCycles < CYCLES_PER_FRAME) {
			currCycles += (uint32_t)emulateInstruction(CPU);
		}
		currCycles += interruptI8080(CPU, 2);
		currCycles -= CYCLES_PER_FRAME;

		getPixelArray(CPU, pixels);
		draw(display, pixels);

		uint64_t frameElapsed = SDL_GetPerformanceCounter() - frameStart;
		if(frameElapsed < targetFrameTicks) {
			uint64_t remainingTicks = targetFrameTicks - frameElapsed;
			uint32_t remainingMs = (uint32_t)((remainingTicks * 1000) / perfFreq);
			if(remainingMs > 0) {
				SDL_Delay(remainingMs);
			}
		}
	}

	free(pixels);
	destroyDisplay(display);
	destroyI8080(CPU);
	SDL_Quit();
	return EXIT_SUCCESS;
#endif
}
