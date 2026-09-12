#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "essentials/HELL.h"
#include "essentials/timeWizard.h"
#include "player/player.h"
#include "map/map.h"

SDL_Window *window = nullptr;
SDL_Renderer *renderer = nullptr;

Map map(1);
Player player;


bool init(){
		if (!SDL_Init(SDL_INIT_VIDEO)){
				SDL_Log("Cant init SDL_VIDEO : %s", SDL_GetError());
				return false;
		}

		if (!SDL_CreateWindowAndRenderer("Fishyy", SCREENWIDTH, SCREENHEIGHT, 0, &window, &renderer)){
				SDL_Log("Cant create window/renderer: %s", SDL_GetError());
				return false;
		}

		return true;
}

void close(){
		SDL_DestroyRenderer(renderer);
		renderer = nullptr;
		SDL_DestroyWindow(window);
		window = nullptr;

		SDL_Quit();
}

void drawWorld(){
		SDL_SetRenderDrawColor(renderer, 0,0,0,255);
		SDL_RenderClear(renderer);
		
		map.draw(renderer, player.getPos());
		
		SDL_RenderPresent(renderer);
}

int main(int argc, char* argv[]){
		if (!init())	
				return 0;

		bool quit = false;
		SDL_Event e;
		SDL_zero(e);

		TimeWizard timeWizard;
		while(!quit){
				timeWizard.getCurTime();

				while(SDL_PollEvent(&e)){
						if (e.type == SDL_EVENT_QUIT) 
								quit = true;
				}

				player.movement(deltaTime*6);
				

				//Alter me if you want to draw more things!
				drawWorld();

				timeWizard.frameCap();
		}
		return 0;
}
