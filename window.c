#define WINDOW_C

#include <stdlib.h>
#include <stdio.h>
#include <SDL2/SDL.h>

#include "window.h"

static SDL_Window* createWindow(int width, int height);
static SDL_Renderer* createRenderer(SDL_Window *window, int width, int height);
static SDL_Texture* createTexture(SDL_Renderer *renderer, int width, int height);

void initSDL(void) {
	if(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
		fprintf(stderr, "Error al inicializar SDL2: %s\n", SDL_GetError());
		exit(EXIT_FAILURE);
	}
}

struct Display* initDisplay(int width, int height) {
	struct Display *display = malloc(sizeof(struct Display));
	if(display == NULL) {
		fprintf(stderr, "Couldn't allocate memory for display\n");
		return NULL;
	}

	display->dispWidth = width;
	display->dispHeight = height;
	display->window = NULL;
	display->renderer = NULL;
	display->texture = NULL;
	display->buffer = malloc((size_t)width * (size_t)height);
	if(display->buffer == NULL) {
		fprintf(stderr, "Couldn't allocate memory for display buffer\n");
		free(display);
		return NULL;
	}

	display->window = createWindow(WINDOW_WIDTH, WINDOW_HEIGHT);
	display->renderer = createRenderer(display->window, width, height);
	if(!display->renderer) {
		fprintf(stderr, "Error al inicializar renderer: %s\n", SDL_GetError());
		destroyDisplay(display);
		return NULL;
	}

	display->texture = createTexture(display->renderer, width, height);
	if(!display->texture) {
		fprintf(stderr, "Error al inicializar texture: %s\n", SDL_GetError());
		destroyDisplay(display);
		return NULL;
	}

	return display;
}

void destroyDisplay(struct Display *display) {
	if(display == NULL) return;

	if(display->texture) SDL_DestroyTexture(display->texture);
	if(display->renderer) SDL_DestroyRenderer(display->renderer);
	if(display->window) SDL_DestroyWindow(display->window);
	free(display->buffer);
	free(display);
}

void draw(struct Display *display, uint8_t *pixels) {
	int nPixels = display->dispHeight * display->dispWidth;
	for(int i = 0; i < nPixels; i++) {
		display->buffer[i] = pixels[i] ? 0xff : 0x00;
	}
	int pitch = display->dispWidth * (int)sizeof(uint8_t);
	SDL_UpdateTexture(display->texture, NULL, display->buffer, pitch);
	SDL_RenderClear(display->renderer);
	SDL_RenderCopy(display->renderer, display->texture, NULL, NULL);
	SDL_RenderPresent(display->renderer);
}

static SDL_Window* createWindow(int width, int height) {
	SDL_Window *window = SDL_CreateWindow(
		"Space Invaders",
		SDL_WINDOWPOS_CENTERED,
		SDL_WINDOWPOS_CENTERED,
		width, height,
		SDL_WINDOW_SHOWN
	);

	if(!window) {
		fprintf(stderr, "Error al crear la ventana: %s\n", SDL_GetError());
		SDL_Quit();
		exit(EXIT_FAILURE);
	}

	return window;
}

static SDL_Renderer* createRenderer(SDL_Window *window, int width, int height) {
	/* Pacing is handled explicitly via SDL_GetPerformanceCounter in main.c */
	SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
	if(renderer) {
		SDL_RenderSetLogicalSize(renderer, width, height);
	}
	return renderer;
}

static SDL_Texture* createTexture(SDL_Renderer *renderer, int width, int height) {
	SDL_Texture *texture = SDL_CreateTexture(
		renderer,
		SDL_PIXELFORMAT_RGB332,
		SDL_TEXTUREACCESS_STREAMING,
		width, height
	);

	return texture;
}
