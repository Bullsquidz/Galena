#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "essentials/HELL.h"
#include "essentials/timeWizard.h"
#include "player/player.h"
#include "map/map.h"
#include "texture/textureTown.h"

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

		destroyTextures();

		SDL_Quit();
}

void drawToScreen(){
		SDL_SetRenderDrawColor(renderer, 0,0,0,255);
		SDL_RenderClear(renderer);
		//Blacks out screen from previous frame.

		map.draw(renderer, player.getPos());
		

		//Show to screen.
		SDL_RenderPresent(renderer);
}

int main(int argc, char* argv[]){
		if (!init())	
				return 0;
		SDL_SetRenderVSync(renderer, 1); 
		
		if (!initTextures(renderer))
				return 1;
		
		player.setTPos(15 * cellSize, 15 * cellSize);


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

				ivec2 pdir = player.inputMovement();
				if (pdir.x != 0 || pdir.y != 0)		
						pdir = map.checkMovementBounds(player.getTPos(), pdir);

				player.movement(deltaTime*5, pdir);
				
				//Alter me if you want to draw more things!
				drawToScreen();

				//timeWizard.frameCap();
		}
		return 0;
}
