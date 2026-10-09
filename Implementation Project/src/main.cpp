#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <string>
#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>


#include <iostream>

#include "essentials/HELL.h"
#include "game.h"
#include "essentials/timeWizard.h"
#include "player/player.h"
#include "map/map.h"
#include "texture/textureTown.h"
#include "font/font.h"
#include "creation/characterCreation.h"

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

void startWorld(){
		player.setTPos(15 * cellSize, 15 * cellSize);
		map.placeItem(POTION_RED,   ivec2(12,12));
		map.placeItem(POTION_RED,   ivec2(12,13));
		map.placeItem(POTION_GREEN, ivec2(11,27));
		map.placeItem(POTION_BLUE,  ivec2(29, 8));
		map.placeItem(SWORD,        ivec2(15,12));
}

int main(int argc, char* argv[]){

		if (!SDLInit())
				return 1;


		CharacterCreation creation;
		creation.start(window);

		GameState gameState = GameState::CREATION;

		bool quit = false;
		SDL_Event e;
		SDL_zero(e);
		

		

		while(SDL_PollEvent(&e)){
						if(e.type==SDL_EVENT_QUIT){
								quit = true;
								continue;}

						if(gameState==GameState::CREATION){
								creation.handleEvent(e);}
		}

		if (gameState == GameState::CREATION && creation.isDone()){
						player.setCharacter(creation.getName(), creation.getChosenClass(),creation.getChosenAttributes());
						startWorld();
						gameState = GameState::PLAYING;
				}

		Game game(window,renderer);


		game.RUN();

		SDLClose();
		return 0;
}
