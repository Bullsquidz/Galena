#ifndef SCENES_H
#define SCENES_H

#include <SDL3/SDL.h>

#include "essentials/HELL.h"
#include <string>

class Scene{

		public:
				bool INIT();
				void LOGIC();
				void DRAW();
				void RUN();
				void CLOSE();

		private:
				std::string fpsCounter;
				float clock = 0;

				bool quit = false;
				SDL_Event e;
};

#endif
