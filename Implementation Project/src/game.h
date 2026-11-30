#ifndef GAME_H
#define GAME_H

#include <SDL3/SDL.h>
#include <string>

#include <SDL3_mixer/SDL_mixer.h>




#include "essentials/HELL.h"
#include "essentials/timeWizard.h"

#include "creation/characterCreation.h"
#include "player/player.h"

#include "entity/entity.h"
#include "map/map.h"
#include "texture/textureTown.h"
#include "font/font.h"
#include "entity/entityManager.h"


enum GameState{
	CREATION,
	GAME
};

class Game{
		public:
				Game(SDL_Window* w, SDL_Renderer* r);
				bool INIT();
				void LOGIC();
				void DRAW();
				void RUN();
				void CLOSE();
        int level=0;

		private:
				SDL_Window *window = nullptr;
				SDL_Renderer *renderer = nullptr;
				GameState gameState = CREATION;


				Map map;
				Player* player;
				EntityManager entityManager;
				
				Creation characterCreation;
				
				TimeWizard timeWizard;
				std::string fpsCounter;
				float clock = 0;

				bool loadFloor(const std::string& filename);

				//GameShit
				bool quit = false;
				SDL_Event e;
				bool handleNPCInput(const SDL_Event& event);

};




#endif
