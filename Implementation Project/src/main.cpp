#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <string>
#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>


#include <iostream>

#include "essentials/HELL.h"
#include "game.h"

SDL_Window *window = nullptr;
SDL_Renderer *renderer = nullptr;

bool SDLInit(){
		if (!SDL_Init(SDL_INIT_VIDEO)){
				SDL_Log("Cant init SDL_VIDEO : %s", SDL_GetError());
				return false;
		}
		
		if (!SDL_CreateWindowAndRenderer("Fishyy", SCREENWIDTH, SCREENHEIGHT, 0, &window, &renderer)){
				SDL_Log("Cant create window/renderer: %s", SDL_GetError());
				return false;
		}

			if (!MIX_Init()) {
			SDL_Log("MIX_Init failed: %s", SDL_GetError());
			return false;
		}

		SDL_SetRenderVSync(renderer, 1); 
		return true;
}

void SDLClose(){
		SDL_DestroyRenderer(renderer);
		renderer = nullptr;
		SDL_DestroyWindow(window);
		window = nullptr;
		SDL_Quit();
}

int main(int argc, char* argv[]){

		if (!SDLInit())
				return 1;

		Game game(window,renderer);


		game.RUN();

		SDLClose();
		return 0;
}
