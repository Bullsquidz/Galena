#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>


#include "essentials/HELL.h"
#include "essentials/timeWizard.h"
#include "player/player.h"
#include "map/map.h"
#include "texture/textureTown.h"

#include <SDL3_ttf/SDL_ttf.h>

SDL_Window *window = nullptr;
SDL_Renderer *renderer = nullptr;
TTF_Font* font = nullptr;

TimeWizard timeWizard;
Map map;
Player player;


bool init(){
		if (!SDL_Init(SDL_INIT_VIDEO)){
				SDL_Log("Cant init SDL_VIDEO : %s", SDL_GetError());
				return false;
		}
		
		if (!TTF_Init()) {
				SDL_Log("Failed to initialize SDL_ttf: %s", SDL_GetError());
        return false;
    }
		
		font = TTF_OpenFont("FSEX302.ttf", 36);
		if (!font){
				SDL_Log("Font failed to load : %s", SDL_GetError());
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

		TTF_Quit();
		SDL_Quit();
}

void drawToScreen(){
}

int main(int argc, char* argv[]){
		if (!init())	
				return 0;
		SDL_SetRenderVSync(renderer, 1); 
		
		if (!initTextures(renderer))
				return 1;
		
		player.setTPos(15 * cellSize, 15 * cellSize);
		map.placeItem(POTION_RED, ivec2(12,12));
		map.placeItem(POTION_GREEN, ivec2(11,27));
		map.placeItem(POTION_BLUE, ivec2(29, 8));
		map.placeItem(SWORD, ivec2(15,12));


		


		bool quit = false;
		SDL_Event e;
		SDL_zero(e);

		float clock = 0;
		while(!quit){
				timeWizard.getCurTime();
				clock += deltaTime;
				while(SDL_PollEvent(&e)){
						if (e.type == SDL_EVENT_QUIT) 
								quit = true;
				}

				ivec2 pdir = player.inputMovement();
				if (pdir.x != 0 || pdir.y != 0)		
						pdir = map.checkMovementBounds(player.getTPos(), pdir);

				//PLAYER PICKS UP ITEMS HERE!!!!!
				if (player.movement(deltaTime, pdir))
						player.addItemToInventory(&map.itemList);
				
		

				SDL_SetRenderDrawColor(renderer, 0,0,0,255);
				SDL_RenderClear(renderer);
				//Blacks out screen from previous frame.

				map.draw(renderer, player.getPos(), static_cast<int>(clock));
		

				//Show to screen.
				SDL_RenderPresent(renderer);


				//timeWizard.frameCap();
		}
		return 0;
}
