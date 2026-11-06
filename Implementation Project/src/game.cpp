#include "game.h"
#include "creation/characterCreation.h"

Game::Game(SDL_Window* w, SDL_Renderer* r){
	window = w;
	renderer = r;
	SDL_zero(e);
}



enum class GameState{
	CREATION,
	PLAYING
};


void Game::CLOSE(){
	destroyTextures();
	player = nullptr;
}

bool Game::INIT(){
	if (!initTextures(renderer))
		return false;

	player=entityManager.createPlayer(20, 3, 1, 1,fvec2(15*cellSize, 15*cellSize));
	//In the future, this can be done through a script or something where it comes from some file.


	entityManager.placeItem(RED_POTION, fvec2(12,12));
	entityManager.placeItem(RED_POTION, fvec2(12,13));
	entityManager.placeItem(GREEN_POTION, fvec2(11,27));
	entityManager.placeItem(BLUE_POTION, fvec2(29, 8));
	entityManager.placeItem(SWORD, fvec2(15,12));
	entityManager.placeEntity(TEST_DUMMY, fvec2(30,18));
	entityManager.placeEntity(TEST_DUMMY, fvec2(19,18));
	entityManager.placeEntity(TEST_DUMMY, fvec2(21,15));



	// if(level==0){//For setting up the character and for testing purposes on later levels alter the parameter
			// 	player->setPos(fvec2(15 * cellSize, 15 * cellSize));
			// }
	
	if(level==0){
		player->setPos(fvec2(15*cellSize, 15*cellSize));//TPos(15 * cellSize, 15 * cellSize);
		player->setTPos(15*cellSize, 15*cellSize);}
	

	return true;
}






void Game::LOGIC(){
	fpsCounter = std::to_string(static_cast<uint8_t>(std::round(timeWizard.getCurTime())));
	clock += deltaTime;





	MIX_Mixer* mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);



	MIX_Audio* hitSound=MIX_LoadAudio(mixer,"audio/MeleeSound.mp3",false);//Sound for melee Combat
		if (!hitSound){
			SDL_Log("Music Didn't Work Because %s", SDL_GetError());
		}








	//Mob Logic is under here
	if (entityManager.isPlayerTurn()) {
		//made for testing
		//SDL_Log("Player turn active!");

		//Grabs the user's input
		player->input();

		if(player->getDir().x != 0 || player->getDir().y != 0) {
			//Made for testing
			//SDL_Log("Movement key pressed! Dir: %d, %d", player->getDir().x, player->getDir().y);
			map.checkTileBounds(player->getPos(), player->getDir());
			Entity* targetEntity = entityManager.checkEntityBounds(player->getPos(), player->getDir());
			if (targetEntity){
				entityManager.combat(*player, *targetEntity, renderer, clock);
				std::vector<Entity>& entityList = entityManager.getEntityList();
				for (Entity& entity : entityList) {
					if (&entity == targetEntity) {	
						entity.setIsHit(true);

						//Melee Sound Effect
						MIX_Track* hitTrack = MIX_CreateTrack(mixer);
						if (hitTrack && MIX_SetTrackAudio(hitTrack, hitSound)) {
							SDL_PropertiesID hitProperties = SDL_CreateProperties();
							SDL_SetNumberProperty(hitProperties, MIX_PROP_PLAY_LOOPS_NUMBER, 0);
							if (!MIX_PlayTrack(hitTrack, hitProperties)) {
								SDL_Log("Failed to play hit sound Because of %s", SDL_GetError());
								MIX_DestroyTrack(hitTrack);
							}
							SDL_DestroyProperties(hitProperties);
						} else {
							SDL_Log("Failed to make Melee Sound Because of %s", SDL_GetError());
						}
						MIX_DestroyTrack(hitTrack);





						break;
					}
				}
				
			}

			player->setTargetPosition();
			//For testing
			//SDL_Log("Before rotation: %d", entityManager.isPlayerTurn());
			entityManager.rotateTurn();
			//SDL_Log("After rotation: %d", entityManager.isPlayerTurn());
			
			
			
		}
	} else{
		entityManager.moveEntities();
	}



}

void Game::DRAW(){

	map.draw(renderer, player->getPos(), (clock));
	entityManager.draw(renderer, player->getPos());	


	//UI
	player->drawUI(renderer);
	if (player->inventoryOpen())
		player->drawInventory(renderer);
	// if (player->attackMenuOpen())
	// 	player->drawAttackTable(renderer);


	//FPS COUNTER
	printText(renderer, fpsCounter, fvec2(0,0), 8);

	std::vector<Entity>& entities=entityManager.getEntityList();
	for (Entity& entity : entities) {
		if (entity.getIsHit()) {
			entity.drawHitOnSelf(renderer, clock);
			entity.setIsHit(false);
		}
	}
	//timeWizard.frameCap();
}

void Game::RUN(){
	if(!INIT()){//runs init so it should read adjust the location data of the player
		return;}



	//These variables are for creating the player class selection screen
	std::string gameState="Creation";
	CharacterCreation creation;
	creation.start(window);

	//Audio Variables and Audio handlers
	bool music_playing = false;//Tells uf there is music currently playing in the background or not
	MIX_Mixer* mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);//Creat the mixer device for audio stuff

	if(!mixer){
		SDL_Log("Music Didn't Work Because %s", SDL_GetError());
	}

	MIX_Audio* level0_BackgroundMusic=MIX_LoadAudio(mixer,"audio/IntroLevelBackgroundMusic.mp3",false);//Load Music File
	if(!level0_BackgroundMusic){
		SDL_Log("Music Didn't Work Because %s", SDL_GetError());
		MIX_DestroyMixer(mixer); // Fixed function name
	}


	MIX_Track* level0_track = MIX_CreateTrack(mixer);//A track is needed to play the music file
	if(!level0_track) {
		SDL_Log("Music Didn't Work Because %s", SDL_GetError());
		MIX_DestroyAudio(level0_BackgroundMusic);
		MIX_DestroyMixer(mixer); 
	

	}


	if(!MIX_SetTrackAudio(level0_track,level0_BackgroundMusic)){//Set the track to play the audio file/music file
		SDL_Log("Music Didn't Work Because %s", SDL_GetError());
		MIX_DestroyTrack(level0_track);
		MIX_DestroyAudio(level0_BackgroundMusic);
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
		} else{
			music_playing=true;
		}

		
		




		SDL_DestroyProperties(PlayingMusic);}


	while(!quit){
		while(SDL_PollEvent(&e)){//Create SDL event for quiting
			if(e.type==SDL_EVENT_QUIT){
				quit=true;
				break;}
		
			if(gameState=="Creation"){//Attatches the event towards creating the class creation window
				creation.handleEvent(e);
			}
		}	

		if(gameState=="Creation" && creation.isDone()){
			player->setCharacter(creation.getName(),creation.getChosenClass(),creation.getChosenAttributes());
			
			gameState="Playing";
		}//Makes it so we can switch screens from characterCreation to map visuals
	
		


		SDL_SetRenderDrawColor(renderer,0,0,0,255);
		SDL_RenderClear(renderer);//Removes the previous display from user's window

		if(gameState=="Creation"){
			creation.draw(renderer,clock);
			
		}
		else{

			LOGIC();
			DRAW();
		}


		SDL_RenderPresent(renderer);//Presents the new display to the user's window
		
	}

	CLOSE();
}


