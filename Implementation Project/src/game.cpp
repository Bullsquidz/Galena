#include "game.h"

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

		player = entityManager.createPlayer(20, 3, 1, 1);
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

	



//Mob Logic is under here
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



		map.draw(renderer, player->getPos(), (clock));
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
	if(!INIT())//runs init so it should read adjust the location data of the player
			return;


		
	if(level=0){
		player->setPos(fvec2(15*cellSize, 15*cellSize));//TPos(15 * cellSize, 15 * cellSize);
	}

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

	



	//Looping logic for player/enemy logical and Scene Scoping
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


