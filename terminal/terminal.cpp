#include<iostream>
#include<SDL3/SDL_main.h>
#include<SDL3/SDL.h>

int main(int argc, char *argv[]) {
	SDL_Init(SDL_INIT_VIDEO);
	SDL_Window* window = nullptr;
	window = SDL_CreateWindow("Hello World", 320, 240, SDL_WINDOW_RESIZABLE);
	SDL_Delay(3000);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}
