#include "game.h"
#include <utility>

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

		entityManager.placeItem(RED_POTION, fvec2(12,12));
		entityManager.placeItem(RED_POTION, fvec2(12,13));
		entityManager.placeItem(GREEN_POTION, fvec2(11,27));
		entityManager.placeItem(BLUE_POTION, fvec2(29, 8));
		entityManager.placeItem(SWORD, fvec2(15,12));
		entityManager.placeEntity(TEST_DUMMY, fvec2(30,18));
		entityManager.placeEntity(TEST_DUMMY, fvec2(19,18));
		entityManager.placeEntity(TEST_DUMMY, fvec2(21,15));
		NPC merchant(
				"Merchant",
				TEST_DUMMY,
				ivec2(16, 15),
				{
						"Welcome, traveler!",
						"Take a look at my wares."
				}
		);

		merchant.addItemForSale(RED_POTION, 10);
		merchant.addItemForSale(GREEN_POTION, 15);
		merchant.addItemForSale(BLUE_POTION, 20);
		merchant.addItemForSale(SWORD, 50);

		map.placeNPC(std::move(merchant));

		return true;
}

void Game::LOGIC(){
		if (gameState == CREATION)
				return;
		if (NPC* npc = map.getOpenNPC()) {
				const fvec2 playerPos = player->getPos();

				const ivec2 playerTile(
						static_cast<int>(playerPos.x / cellSize),
						static_cast<int>(playerPos.y / cellSize)
				);

				player->setDir(ivec2(0, 0));

				if (npc->isAdjacentTo(playerTile))
						return;

				npc->close();
		}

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

		map.drawNPCUI(renderer, player->getGold());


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
										player->addGold(100);
										//To change which floor is loaded uncomment this function can change filename too
										// if (!loadFloor("floor01.txt")) {
										// 		SDL_Log("Failed to load the first floor.");
										// 		quit = true;
										// 		break;
										// }
										gameState = GAME;
								}
								break;
						}
						if (handleNPCInput(e))
							continue;
						player->input(e);
				}

				LOGIC();
				DRAW();
		}
		CLOSE();
}
bool Game::handleNPCInput(const SDL_Event& event) {
		if (gameState != GAME || player == nullptr)
				return false;

		const fvec2 playerPos = player->getPos();

		const ivec2 playerTile(
				static_cast<int>(playerPos.x / cellSize),
				static_cast<int>(playerPos.y / cellSize)
		);

		NPC* npc = map.getOpenNPC();

		if (npc != nullptr) {
				player->setDir(ivec2(0, 0));

				if (!npc->isAdjacentTo(playerTile)) {
						npc->close();
						return true;
				}

				if (event.type == SDL_EVENT_KEY_DOWN &&
						!event.key.repeat) {
						switch (event.key.key) {
								case SDLK_ESCAPE:
										npc->close();
										break;

								case SDLK_E:
										npc->interact();
										break;

								case SDLK_1:
										npc->purchase(*player, 0);
										break;

								case SDLK_2:
										npc->purchase(*player, 1);
										break;

								case SDLK_3:
										npc->purchase(*player, 2);
										break;

								case SDLK_4:
										npc->purchase(*player, 3);
										break;

								case SDLK_5:
										npc->purchase(*player, 4);
										break;

								default:
										break;
						}
				}
				return true;
		}

		if (event.type == SDL_EVENT_KEY_DOWN &&
				!event.key.repeat &&
				event.key.key == SDLK_E &&
				entityManager.isPlayerTurn() &&
				!player->inventoryOpen()) {
				npc = map.getNearbyNPC(playerTile);

				if (npc != nullptr) {
						player->setDir(ivec2(0, 0));
						npc->interact();
						return true;
				}
		}

		return false;
}

bool Game::loadFloor(const std::string& filename) {
		// Change floors only when movement has finished.
		if (player == nullptr || !entityManager.isPlayerTurn())
				return false;

		if (!map.loadFromFile(filename))
				return false;

		entityManager.clearFloor();

		const ivec2 spawn = map.getSpawnTile();

		player->setDir(ivec2(0, 0));

		player->setPos(fvec2(
				spawn.x * cellSize,
				spawn.y * cellSize
		));

		return true;
}


