#include "map.h"

Map::Map(int seed){
		/*for (int y = 0; y < mapSize; y++){
				for (int x = 0; x < mapSize; x++){ 
						valueMap[y][x] = 0;
				}
		}*/
}

ivec2 Map::checkMovementBounds(ivec2 pos, ivec2 dir){
		if (!tileDict[valueMap[(pos.y / cellSize) + dir.y][(pos.x / cellSize) + dir.x]].passable)
				return ivec2(0,0);
		
		return dir;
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

						tileDict[valueMap[y][x]].texture.render(renderer, 
										fvec2(x * cellSize - pos.x + HALFSW - halfCS, 
												y * cellSize - pos.y + HALFSH - halfCS));
				}
		}

		//DRAW PLAYER
		//
		
		tileDict[2].texture.render(renderer, fvec2(HALFSW - halfCS, HALFSH - halfCS));

		//DRAW ENTITIES
		//
		//DRAW OBJS
}

