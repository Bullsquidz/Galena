#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <string>
#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>


#include <iostream>

#include "essentials/HELL.h"
#include "game.h"
#include "player/player.h"
#include "essentials/timeWizard.h"


#include "map/map.h"
#include "texture/textureTown.h"
#include "font/font.h"
#include "creation/characterCreation.h"

SDL_Window *window = nullptr;
SDL_Renderer *renderer = nullptr;

bool SDLInit(){//Initializes all SDL Variables and Libraries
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

void SDLClose(){//Shuts down the application
		SDL_DestroyRenderer(renderer);
		renderer = nullptr;
		SDL_DestroyWindow(window);
		window = nullptr;
		SDL_Quit();
}


//Defining Global Variables
int level=0;
Player player;




//Game Set up Area
int main(int argc, char* argv[]){
	

	if (!SDLInit())
			return 1;


	CharacterCreation creation;
	
	creation.start(window);

	std::string gameState="Creation";

	bool quit = false;
	SDL_Event e;
	SDL_zero(e);
	

	

	while(SDL_PollEvent(&e)){
		if(e.type==SDL_EVENT_QUIT){
				quit = true;
				continue;}

		if(gameState=="Creation"){
				creation.handleEvent(e);}
	}

	if (gameState == "Creation" && creation.isDone()){
			player.setCharacter(creation.getName(), creation.getChosenClass(), creation.getChosenAttributes());
			gameState = "Playing";
			}

	

	Game game(window,renderer);
	game.RUN();

	SDLClose();
	return 0;
}
