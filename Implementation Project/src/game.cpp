#include "game.h"
#include "item/item.h"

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

		entityManager.placeItem(LESSER_RED_POTION, fvec2(12,12));
		entityManager.placeItem(LESSER_RED_POTION, fvec2(12,13));
		entityManager.placeItem(LESSER_GREEN_POTION, fvec2(11,27));
		entityManager.placeItem(LESSER_BLUE_POTION, fvec2(29, 8));
		entityManager.placeItem(SWORD, fvec2(15,12));
		entityManager.placeItem(SWORD, fvec2(18,10));

		entityManager.placeItem(WANDERER_BOOTS,				fvec2(15,29));
		entityManager.placeItem(WANDERER_MASK,				fvec2(16,30));
		entityManager.placeItem(WANDERER_ROBE,				fvec2(17,31));
		entityManager.placeItem(RING_OF_STRENGTH,			fvec2(18,30));
		entityManager.placeItem(RING_OF_TBELL,				fvec2(19,28));
		entityManager.placeItem(EVIL_SWORD,						fvec2(20,28));
		entityManager.placeItem(GREATER_RED_POTION,		fvec2(21,28));
		entityManager.placeItem(GREATER_GREEN_POTION,	fvec2(22,28));
		entityManager.placeItem(GREATER_BLUE_POTION,	fvec2(23,29));

		entityManager.placeEntity(TEST_DUMMY, fvec2(30,18));
		entityManager.placeEntity(TEST_DUMMY, fvec2(19,18));
		entityManager.placeEntity(TEST_DUMMY, fvec2(21,15));

		return true;
}

void Game::LOGIC(){
		if (gameState == CREATION)
				return;

		if (entityManager.isPlayerTurn()) {
				//player->input();

				if (player->getDir().x != 0 || player->getDir().y != 0) {
						map.checkTileBounds(player->getPos(), player->getDir());
						Entity* targetEntity = entityManager.checkEntityBounds(player->getPos(), player->getDir());
						if (targetEntity){
								entityManager.combat(*player, *targetEntity);
						}

						player->setTargetPosition();
						entityManager.rotateTurn();
				}
				else if (Item* ITD = player->itemToDrop(); ITD != nullptr){
						entityManager.placeItem(static_cast<ITEM>(ITD->id), player->getTPos(), ITD->amount, DROPPED);
						player->dropSaidItem();
				}
		} else {
				entityManager.moveEntities();
		}

}

void Game::DRAW(){
		SDL_SetRenderDrawColor(renderer, 0,0,0,255);
		SDL_RenderClear(renderer);
		//Blacks out screen from previous frame.

		if (gameState == CREATION){
				characterCreation.DRAW(renderer,clock);
				printText(renderer, fpsCounter, fvec2(0,0), 8);
				SDL_RenderPresent(renderer);
				timeWizard.frameCap();
				return;
		}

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
				fpsCounter = std::to_string(
								static_cast<uint8_t>(
										std::round(timeWizard.getCurTime())));
		clock += deltaTime;

				while(SDL_PollEvent(&e)){
						if (e.type == SDL_EVENT_QUIT) 
								quit = true;

						if (gameState == CREATION){
								if (characterCreation.LOGIC(window,e)){
										player = entityManager.createPlayer(
																characterCreation.GETPLAYER());
										player->setPos(fvec2(15*cellSize, 15*cellSize));
										gameState = GAME;
								}
								break;
						}

						player->input(e);
				}

				LOGIC();
				DRAW();
		}
		CLOSE();
}


