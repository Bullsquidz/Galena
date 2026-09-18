#include "map.h"

Map::Map(int seed){
		/*for (int y = 0; y < mapSize; y++){
				for (int x = 0; x < mapSize; x++){ 
						valueMap[y][x] = 0;
				}
		}*/
}

void Map::draw(SDL_Renderer* renderer, fvec2 pos){


		//This simply adjusts the view border so tiles will only be drawn if its 
		//	in view of the camera while centering on player position.
		//
		// I may add a toggle for fixed screen position for dungeons, but we'll see.
		//
		
		float temp = pos.x - HALFSW;
		float xstart = (temp < 0)? 0 : (temp / cellSize);
		temp = ((pos.x + HALFSW) / cellSize) + halfCS;
		float xend = (temp > mapSize)? mapSize : temp;

		temp = pos.y - HALFSH;
		float ystart = (temp < 0)? 0 : temp / cellSize;
		temp = ((pos.y + HALFSH) / cellSize) + halfCS;
		float yend = (temp > mapSize)? mapSize : temp;


		for (int y = std::floor(ystart); y < std::ceil(yend); y++){
				for (int x = std::floor(xstart); x < std::ceil(xend); x++){
						//SDL_Log("x: %d   y: %d, VALUE: %d, NAME: %s", x, y, 
						//				valueMap[y][x], tileDict[valueMap[y][x]].name.c_str());	
						//SDL_FRect curCell(x * cellSize - pos.x + HALFSW - halfCS, 
						//								y * cellSize - pos.y + HALFSH - halfCS, 
						//								cellSize, cellSize);

						//float color = valueMap[y][x] * 255;
						//if (color < 0) color = 0; if (color > 255) color = 255;
						

						//MARKS THE ORIGIN OF MAP.
						//I DONT HAVE TEXTURES WORKING SO I WANNA KNOW IF
						//MOVEMENT IS WORKING RN.
						//if (x == 0 && y == 0) color = 255;

						tileDict[valueMap[y][x]].texture.render(renderer, 
										fvec2(x * cellSize - pos.x + HALFSW - halfCS, 
												y * cellSize - pos.y + HALFSH - halfCS), 
										ivec2(cellSize, cellSize));
						//SDL_SetRenderDrawColor(renderer, color, color, color,255);
						//SDL_RenderFillRect(renderer, &curCell);
				}
		}

		//DRAW PLAYER
		//
		SDL_FRect center(SCREENWIDTH/2 - cellSize/2, SCREENHEIGHT/2 - cellSize/2, cellSize, cellSize);
		SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
		SDL_RenderFillRect(renderer, &center);
		//DRAW ENTITIES
		//
		//DRAW OBJS
}

