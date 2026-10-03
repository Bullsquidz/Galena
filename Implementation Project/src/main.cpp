#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <string>

#include <iostream>

#include "essentials/HELL.h"
#include "essentials/timeWizard.h"
#include "player/player.h"
#include "map/map.h"
#include "texture/textureTown.h"
#include "font/font.h"
#include "creation/characterCreation.h"

SDL_Window *window = nullptr;
SDL_Renderer *renderer = nullptr;

TimeWizard timeWizard;
Map map;
Player player;

enum class GameState{
		CREATION,
		PLAYING
};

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

void startWorld(){
		player.setTPos(15 * cellSize, 15 * cellSize);
		map.placeItem(POTION_RED,   ivec2(12,12));
		map.placeItem(POTION_RED,   ivec2(12,13));
		map.placeItem(POTION_GREEN, ivec2(11,27));
		map.placeItem(POTION_BLUE,  ivec2(29, 8));
		map.placeItem(SWORD,        ivec2(15,12));
}

int main(int argc, char* argv[]){
		if (!init())
				return 0;
		SDL_SetRenderVSync(renderer, 1);

		if (!initTextures(renderer))
				return 1;

		CharacterCreation creation;
		creation.start(window);

		GameState gameState = GameState::CREATION;

		bool quit = false;
		SDL_Event e;
		SDL_zero(e);

		float clock = 0;
		while(!quit){
				uint8_t fps = static_cast<uint8_t>(std::round(timeWizard.getCurTime()));
				std::string fpsCounter = std::to_string(fps);

				clock += deltaTime;
				while(SDL_PollEvent(&e)){
						if (e.type == SDL_EVENT_QUIT){
								quit = true;
								continue;
						}

						if (gameState == GameState::CREATION)
								creation.handleEvent(e);
				}

				if (gameState == GameState::CREATION && creation.isDone()){
						player.setCharacter(creation.getName(),
										creation.getChosenClass(),
										creation.getChosenAttributes());
						startWorld();
						gameState = GameState::PLAYING;
				}

				SDL_SetRenderDrawColor(renderer, 0,0,0,255);
				SDL_RenderClear(renderer);
				//Blacks out screen from previous frame.

				if (gameState == GameState::CREATION){
						creation.draw(renderer, clock);
				}
				else {
						ivec2 pdir = player.inputMovement();
						if (pdir.x != 0 || pdir.y != 0)
								pdir = map.checkMovementBounds(player.getTPos(), pdir);

						if (player.movement(deltaTime, pdir)) //Once movement completed
								player.addItemToInventory(&map.itemList);

						map.draw(renderer, player.getPos(), static_cast<int>(clock));

						if (player.inventoryOpen()){
								player.drawInventory(renderer);
						}
				}

				printText(renderer, fpsCounter, fvec2(0,0), 8);
				//Show to screen.
				SDL_RenderPresent(renderer);

				//timeWizard.frameCap();
		}

		close();
		return 0;
}
