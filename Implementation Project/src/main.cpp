#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <string>
#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>


#include <iostream>

#include "essentials/HELL.h"
#include "essentials/timeWizard.h"
#include "player/player.h"
#include "map/map.h"
#include "texture/textureTown.h"
#include "font/font.h"

SDL_Window *window = nullptr;
SDL_Renderer *renderer = nullptr;

TimeWizard timeWizard;
Map map;
Player player;






bool init(){
	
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

int main(int argc, char* argv[]){
		if (!init())	
				return 0;
		SDL_SetRenderVSync(renderer, 1); 
		
		if (!initTextures(renderer))
				return 1;
		
		player.setTPos(15 * cellSize, 15 * cellSize);
		map.placeItem(POTION_RED, ivec2(12,12));
		map.placeItem(POTION_RED, ivec2(12,13));
		map.placeItem(POTION_GREEN, ivec2(11,27));
		map.placeItem(POTION_BLUE, ivec2(29, 8));
		map.placeItem(SWORD, ivec2(15,12));




	
int level = 0;//Current Starting Level
bool music_playing = false;//Tells uf there is music currently playing in the background or not

MIX_Mixer* mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);//Creat the mixer device for audio stuff
if (!mixer){
    SDL_Log("Music Didn't Work Because %s", SDL_GetError());
    close();
    return 1;
}

MIX_Audio* level0_BackgroundMusic=MIX_LoadAudio(mixer,"audio/IntroLevelBackgroundMusic.mp3",false);//Load Music File
if(!level0_BackgroundMusic){
    SDL_Log("Music Didn't Work Because %s", SDL_GetError());
    MIX_DestroyMixer(mixer); // Fixed function name
    close();
    return 1;
}


MIX_Track* level0_track = MIX_CreateTrack(mixer);//A track is needed to play the music file
if(!level0_track) {
    SDL_Log("Music Didn't Work Because %s", SDL_GetError());
    MIX_DestroyAudio(level0_BackgroundMusic);
    MIX_DestroyMixer(mixer); 
    close();
    return 1;
}


if(!MIX_SetTrackAudio(level0_track,level0_BackgroundMusic)){//Set the track to play the audio file/music file
    SDL_Log("Music Didn't Work Because %s", SDL_GetError());
    MIX_DestroyTrack(level0_track);
    MIX_DestroyAudio(level0_BackgroundMusic);
    MIX_DestroyMixer(mixer); 
    close();
    return 1;
}


if(level==0 && !music_playing){
    SDL_PropertiesID PlayingMusic=SDL_CreateProperties();//Create a SDL Property which handles music
    
    
    SDL_SetNumberProperty(PlayingMusic,MIX_PROP_PLAY_LOOPS_NUMBER,-1);//Set the music to play on loop 
    
    if (!MIX_PlayTrack(level0_track,PlayingMusic)){//Play the audio track attached to the music file and to the SDL Property
        SDL_Log("Music Didn't Work Because %s",SDL_GetError());
        MIX_DestroyTrack(level0_track);
        MIX_DestroyAudio(level0_BackgroundMusic);
        MIX_DestroyMixer(mixer);
    } else {
        music_playing = true;
    }
    
    SDL_DestroyProperties(PlayingMusic); 
}

		//Game Area





		bool quit = false;
		SDL_Event e;
		SDL_zero(e);


		float clock = 0;
		while(!quit){
				uint8_t fps = static_cast<uint8_t>(std::round(timeWizard.getCurTime()));
				std::string fpsCounter = std::to_string(fps);




				clock += deltaTime;
				while(SDL_PollEvent(&e)){
						if (e.type == SDL_EVENT_QUIT) 
								quit = true;
				}

				ivec2 pdir = player.inputMovement();
				if (player.inventoryOpen()){

				}
				if (pdir.x != 0 || pdir.y != 0)		
						pdir = map.checkMovementBounds(player.getTPos(), pdir);


				if (player.movement(deltaTime, pdir)) //Once movement completed
						player.addItemToInventory(&map.itemList);
				
		

				SDL_SetRenderDrawColor(renderer, 0,0,0,255);
				SDL_RenderClear(renderer);
				//Blacks out screen from previous frame.

				map.draw(renderer, player.getPos(), clock);
		
		


				if (player.inventoryOpen()){
						player.drawInventory(renderer);
				}



				printText(renderer, fpsCounter, fvec2(0,0), 8);
				//Show to screen.
				SDL_RenderPresent(renderer);


				//timeWizard.frameCap();
		}
		return 0;
}
