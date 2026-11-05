#ifndef UI_H
#define UI_H

#include <SDL3/SDL.h>
#include "essentials/HELL.h"

class UI_Window{
		public:
		UI_Window(SDL_Renderer* rend, fvec2 p, fvec2 s, int padding = 8) { 
				pos = p; 
				size = s; 
				pad = padding;

				outline = {pos.x - 1, pos.y - 1, size.x + 2, size.y + 2};
				window  = {pos.x, pos.y, size.x, size.y};

				SDL_SetRenderDrawColor(rend, 0xFF, 0xFF, 0xFF, 0xFF);
				SDL_RenderFillRect(rend, &outline);
				SDL_SetRenderDrawColor(rend, 0x00, 0x00, 0x00, 0xFF);
				SDL_RenderFillRect(rend, &window);
		};
		fvec2 pos;
		fvec2 size;
		int pad;

		private:
		SDL_FRect outline;
		SDL_FRect window;
};


#endif
