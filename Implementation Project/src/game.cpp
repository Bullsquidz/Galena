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

	return true;
}

void Game::LOGIC(){
	if (gameState == CREATION)
		return;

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
				entityManager.rotateTurn();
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
					player = entityManager.createPlayer(characterCreation.GETPLAYER());

					player->setPos(fvec2(15*cellSize, 15*cellSize));
					gameState = GAME;

				}
				break;
			}
			player->input(e);//Player input is only being processed when the game is in the GAME state, so input is off when in the CREATIOn state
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


