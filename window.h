#ifndef WINDOW_H
#define WINDOW_H

#include <SDL2/SDL.h>
#include <stdint.h>

/* 3x scale of the 224x256 portrait screen */
#define WINDOW_WIDTH 672
#define WINDOW_HEIGHT 768

struct Display {
	int dispWidth, dispHeight;

	SDL_Window *window;
	SDL_Renderer *renderer;
	SDL_Texture *texture;
	uint8_t *buffer;
};

void initSDL(void);
struct Display* initDisplay(int width, int height);
void destroyDisplay(struct Display *display);

void draw(struct Display *display, uint8_t *pixels);

#endif
