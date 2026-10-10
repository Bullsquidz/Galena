#include "game.h"

Game::Game(SDL_Window* w, SDL_Renderer* r){
		window = w;
		renderer = r;
		SDL_zero(e);
}

void Game::CLOSE(){
		destroyTextures();
		player = nullptr;
}

bool Game::INIT(){
		if (!initTextures(renderer))
				return false;

		Creation characterCreation;
		player = entityManager.createPlayer(characterCreation.BEGIN(window,renderer,clock));
		//In the future, this can be done through a script or something where it comes from some file.
		player->setPos(fvec2(15*cellSize, 15*cellSize));//TPos(15 * cellSize, 15 * cellSize);

		entityManager.placeItem(RED_POTION, fvec2(12,12));
		entityManager.placeItem(RED_POTION, fvec2(12,13));
		entityManager.placeItem(GREEN_POTION, fvec2(11,27));
		entityManager.placeItem(BLUE_POTION, fvec2(29, 8));
		entityManager.placeItem(SWORD, fvec2(15,12));
		entityManager.placeEntity(TEST_DUMMY, fvec2(30,18));
		entityManager.placeEntity(TEST_DUMMY, fvec2(19,18));
		entityManager.placeEntity(TEST_DUMMY, fvec2(21,15));

		return true;
}

void Game::LOGIC(){
		fpsCounter = std::to_string(static_cast<uint8_t>(std::round(timeWizard.getCurTime())));
		clock += deltaTime;
	
		if (entityManager.isPlayerTurn()) {
				player->input();

				if (player->getDir().x != 0 || player->getDir().y != 0) {
						map.checkTileBounds(player->getPos(), player->getDir());
						Entity* targetEntity = entityManager.checkEntityBounds(player->getPos(), player->getDir());
						if (targetEntity){
								entityManager.combat(*player, *targetEntity);
						}

						player->setTargetPosition();
						entityManager.rotateTurn();
				}
		} else {
				entityManager.moveEntities();
		}
}

void Game::DRAW(){
		SDL_SetRenderDrawColor(renderer, 0,0,0,255);
		SDL_RenderClear(renderer);
		//Blacks out screen from previous frame.



		map.draw(renderer, player->getPos(), static_cast<int>(clock));
		entityManager.draw(renderer, player->getPos());	


		//UI
		player->drawUI(renderer);
		if (player->inventoryOpen())
				player->drawInventory(renderer);


		//FPS COUNTER
		printText(renderer, fpsCounter, fvec2(0,0), 8);




		//Show to screen.
		SDL_RenderPresent(renderer);
		//timeWizard.frameCap();
}

void Game::RUN(){
		if (!INIT())
				return;

		while(!quit){
				while(SDL_PollEvent(&e)){
						if (e.type == SDL_EVENT_QUIT) 
								quit = true;
				}

				LOGIC();
				DRAW();
		}
		CLOSE();
}


