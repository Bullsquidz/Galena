#ifndef MAP_H
#define MAP_H

#include "essentials/HELL.h"
#include <SDL3/SDL.h>
#include <cstdio>
#include <cmath>

class Map{
		public:
		static constexpr int mapSize = 5;

		float valueMap[mapSize][mapSize] = {0.0f};
		
		Map(int seed);
		void draw(SDL_Renderer* renderer, fvec2 p = fvec2(0,0));
};
#endif
