#ifndef GAME_H
#define GAME_H

#include <SDL3/SDL.h>
#include <string>
#include "essentials/HELL.h"
#include "essentials/timeWizard.h"
#include "player/player.h"
#include "entity/entity.h"
#include "map/map.h"
#include "texture/textureTown.h"
#include "font/font.h"
#include "entity/entityManager.h"
#include <SDL3_mixer/SDL_mixer.h>

class Game{
	public:
		Game(SDL_Window* w, SDL_Renderer* r);
		bool INIT();
		void LOGIC();
		void DRAW();
		void RUN();
		void CLOSE();


		MIX_Mixer* mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);



		MIX_Audio* hitSound=MIX_LoadAudio(mixer,"audio/MeleeSound.mp3",false);//Sound for melee Combat
		


	private:
		SDL_Window *window = nullptr;
		SDL_Renderer *renderer = nullptr;


		Map map;
		Player* player;
		EntityManager entityManager;
		
		TimeWizard timeWizard;
		std::string fpsCounter;
		float clock = 0;



		//GameShit
		bool quit = false;
		SDL_Event e;

			










};


#endif
