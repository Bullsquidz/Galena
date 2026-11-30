#include "game.h"
#include <utility>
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

	if (!MIX_Init()) {
		SDL_Log("MIX_Init failed: %s", SDL_GetError());
		return false;
	}

	//Bug Report: Dropping Items on the ground can cause a duplication bug
	entityManager.placeItem(LESSER_RED_POTION, fvec2(12,12));
	entityManager.placeItem(LESSER_RED_POTION, fvec2(12,13));
	entityManager.placeItem(LESSER_GREEN_POTION, fvec2(11,27));
	entityManager.placeItem(LESSER_BLUE_POTION, fvec2(29, 8));
	entityManager.placeItem(SWORD, fvec2(15,12));
	entityManager.placeItem(SWORD, fvec2(15,13));
	entityManager.placeItem(FIRE_WAND, fvec2(19,10));
	

	entityManager.placeItem(WANDERER_BOOTS,				fvec2(15,29));
	entityManager.placeItem(WANDERER_MASK,				fvec2(16,30));
	entityManager.placeItem(WANDERER_ROBE,				fvec2(17,31));
	entityManager.placeItem(RING_OF_STRENGTH,			fvec2(18,30));
	entityManager.placeItem(RING_OF_TBELL,				fvec2(19,28));
	entityManager.placeItem(EVIL_SWORD,						fvec2(20,28));
	entityManager.placeItem(GREATER_RED_POTION,		fvec2(21,28));
	entityManager.placeItem(GREATER_GREEN_POTION,	fvec2(22,28));
	entityManager.placeItem(GREATER_BLUE_POTION,	fvec2(23,29));

	entityManager.placeContainer(CHEST_SMALL, ivec2(16, 15));
	
	entityManager.placeEntity(TEST_DUMMY, fvec2(30,18));
	entityManager.placeEntity(TEST_DUMMY, fvec2(19,18));
	entityManager.placeEntity(TEST_DUMMY, fvec2(21,15));

 	NPC merchant("Merchant", TEST_DUMMY,ivec2(16, 17),
	{//Merchant's Dialogue
		"Welcome, traveler!",
		"Take a look at my wares."
	});

	//All Items for sale by the merchant
	merchant.addItemForSale(LESSER_RED_POTION, 10);
	merchant.addItemForSale(LESSER_GREEN_POTION, 15);
	merchant.addItemForSale(LESSER_BLUE_POTION, 20);
	merchant.addItemForSale(SWORD, 50);

	map.placeNPC(std::move(merchant));//Place the merchant NPC on the map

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
		if (player->SideArmAttack){
			player->SideArmAttack=false;
			player->SideArmAttackUIShow=false;
			
			int rangedDamage=0;
			SDL_Log("Right hand weapon ID: %d", player->getRightHandWeapon());
    		SDL_Log("Fire Wand ID: %d", FIRE_WAND);

			//List of ranged weapons to alter damage
			if(player->getRightHandWeapon()==FIRE_WAND){
				rangedDamage=player->getIntelligence()+player->getRightHandDamage();
				SDL_Log("Player used Fire Wand for ranged attack with damage: %d", rangedDamage);
			}

      		entityManager.RangedSingleAttack(player->getPos(), player->getDir(), player->SideArmAimDirection, rangedDamage);
			entityManager.rotateTurn();

		}
		else{
			if (player->getDir().x != 0 || player->getDir().y != 0) {
				map.checkTileBounds(player->getPos(), player->getDir());
				Entity* targetEntity = entityManager.checkEntityBounds(player->getPos(), player->getDir());
				if (targetEntity){
					entityManager.combat(*player, *targetEntity);
				}
					// Loots a chest if we bump into one
            Container* targetContainer = entityManager.checkContainerBounds(player->getPos(), player->getDir());
            if (targetContainer){
                targetContainer->loot(player->inventory);
            }

				player->setTargetPosition();
				entityManager.rotateTurn(&map);
			}

			else if (Item* ITD = player->itemToDrop(); ITD != nullptr){
				entityManager.placeItem(static_cast<ITEM>(ITD->id), player->getTPos(), ITD->amount, DROPPED);
				player->dropSaidItem();
			}
		}

	} 
	else {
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

	map.draw(renderer, player->getPos(), clock);
	entityManager.draw(renderer, player->getPos());	
  
	//UI
	player->drawUI(renderer);
	if (player->inventoryOpen())
		player->drawInventory(renderer);
  	map.drawNPCUI(renderer, player->getGold());
  

	if (player->SideArmAttackUIShow){
		player->DrawRangedAttackUI(renderer);
	}


	//FPS COUNTER
	printText(renderer, fpsCounter, fvec2(0,0), 8);



	//Show to screen.
	SDL_RenderPresent(renderer);
	//timeWizard.frameCap();
}

void Game::RUN(){
	if (!INIT())
		return;

	//Audio Variables and Audio handlers
	bool music_playing = false;//Tells uf there is music currently playing in the background or not
	MIX_Mixer* mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);//Creat the mixer device for audio stuff

	if(!mixer){
		SDL_Log("Music Didn't Work Because %s", SDL_GetError());
	}

	MIX_Audio* level0_BackgroundMusic=MIX_LoadAudio(mixer,"audio/IntroLevelBackgroundMusic.mp3",false);//Load Music File
	MIX_Audio* meleeSound=MIX_LoadAudio(mixer,"audio/MeleeSound.mp3",false);//Load Music File
	if(!level0_BackgroundMusic||!meleeSound){
		SDL_Log("Music Didn't Work Because %s", SDL_GetError());
		MIX_DestroyMixer(mixer); // Fixed function name
	}
	


	MIX_Track* level0_track = MIX_CreateTrack(mixer);//A track is needed to play the music file
	MIX_Track* meleeSound_track = MIX_CreateTrack(mixer);//Melee sound track is needed to play the melee sound effect
	if(!level0_track||!meleeSound_track){ 
		SDL_Log("Music Didn't Work Because %s", SDL_GetError());
		MIX_DestroyAudio(level0_BackgroundMusic);
		MIX_DestroyAudio(meleeSound);
		MIX_DestroyMixer(mixer); 
	

	}


	if(!MIX_SetTrackAudio(level0_track,level0_BackgroundMusic)){//Set the track to play the audio file/music file
		SDL_Log("Music Didn't Work Because %s", SDL_GetError());
		MIX_DestroyTrack(level0_track);
		MIX_DestroyAudio(level0_BackgroundMusic);
		MIX_DestroyMixer(mixer); 

	}

	if(!MIX_SetTrackAudio(meleeSound_track,meleeSound)){//Set the track to play the audio file/music file
		SDL_Log("Music Didn't Work Because %s", SDL_GetError());
		MIX_DestroyTrack(meleeSound_track);
		MIX_DestroyAudio(meleeSound);
		MIX_DestroyMixer(mixer); 

	}

	if(level==0 && !music_playing){
		SDL_PropertiesID PlayingMusic=SDL_CreateProperties();//Create a SDL Property which handles music


		SDL_SetNumberProperty(PlayingMusic,MIX_PROP_PLAY_LOOPS_NUMBER,-1);//Set the music to play on loop 

		if(!MIX_PlayTrack(level0_track,PlayingMusic)){//Play the audio track attached to the music file and to the SDL Property
			SDL_Log("Music Didn't Work Because %s",SDL_GetError());
			MIX_DestroyTrack(level0_track);
			MIX_DestroyAudio(level0_BackgroundMusic);
			MIX_DestroyMixer(mixer);
		} 
		else{
			music_playing=true;
		}

		SDL_DestroyProperties(PlayingMusic);}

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
					//  if (!loadFloor("floor01.txt")) {
					//  		SDL_Log("Failed to load the first floor.");
					//  		quit = true;
					//  		break;
					//  }
					gameState = GAME;
				}
				break;
			}
			if (handleNPCInput(e))
				continue;
			if (level == 0 &&
				e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat && e.key.key == SDLK_E && entityManager.isPlayerTurn() &&
				!player->inventoryOpen() && !player->SideArmAttackUIShow && !player->SideArmAttack && player->itemToDrop() == nullptr) {

				const fvec2 tile = player->getTPos();

				if (tile.x == 30 && tile.y == 18) {
					if (loadFloor("floor01.txt"))
						level = 1;
					else
						SDL_Log("Could not load floor01.txt.");
					continue;
				}
			}
			player->input(e);
		}
		LOGIC();

		//Sound Effects for Melee Attacks
		for (Entity& entity : entityManager.entityList) {

			if (entity.meleeOccured){
				//SDL_Log("Melee Occured towards %s", entity.getName().c_str()); //Testing/Debugging Melee
				entity.meleeOccured=false;//Reset their melee status

				SDL_PropertiesID MeleeSoundProperties = SDL_CreateProperties();
				SDL_SetNumberProperty(MeleeSoundProperties, MIX_PROP_PLAY_LOOPS_NUMBER, 0);//Play the sound effect once, indicated by the 0
				MIX_PlayTrack(meleeSound_track, MeleeSoundProperties);
			}
		}
		DRAW();
	}


	CLOSE();//Closes the game and cleans up memory from textures  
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

		if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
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
		spawn.y * cellSize));

	return true;
}
void Game::populateFloor01() {
    // Circle room
    entityManager.placeEntity(TEST_DUMMY, fvec2(19, 11));

    // Square room next to player
    entityManager.placeContainer(CHEST_SMALL, ivec2(11, 3));

    // Bottom room 
    entityManager.placeEntity(TEST_DUMMY, fvec2(7, 18));
    entityManager.placeItem(LESSER_RED_POTION, fvec2(6, 19));
    entityManager.placeItem(FIRE_WAND, fvec2(8, 19));
}
