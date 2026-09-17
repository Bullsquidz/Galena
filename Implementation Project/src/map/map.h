#ifndef MAP_H
#define MAP_H


#include <SDL3/SDL.h>
#include <cstdio>
#include <cmath>

#include "essentials/HELL.h"
#include "texture/textureTown.h"

class Map{
		public:
		static constexpr int mapSize = 5;

		uint8_t valueMap[mapSize][mapSize] = {0};
		
		Map(int seed);
		void draw(SDL_Renderer* renderer, fvec2 p = fvec2(0,0));
};
#endif
