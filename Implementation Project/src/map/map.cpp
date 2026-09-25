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

//Squirrel Noise! it can be use produce the same random number for that position!
//Kinda sick actually, obviously napped but it was by far more simpler than using
//a completely new 2D uint4 array for just the variation that each tile can appear as.
uint32_t squirrel(int x, int y, int min, int max){
		uint32_t v = static_cast<uint32_t>(x) * 0x1f1f1f1f 
										^ static_cast<uint32_t>(y) * 0x5d5d5d5d
										^ 0;
		v *= 0xb5297a4d;
    v ^= (v >> 8);
    v += 0x68e31da4;
    v ^= (v << 8);
    v *= 0x1b56c4f9;
    v ^= (v >> 13);
		uint32_t range = (static_cast<uint32_t>(max)- static_cast<uint32_t>(min))+1;
		return min + static_cast<int>(v % range);
}

void Map::draw(SDL_Renderer* renderer, fvec2 pos, float time){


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


		uint8_t textureID = 0;
		for (int y = std::floor(ystart); y < std::ceil(yend); y++){
				for (int x = std::floor(xstart); x < std::ceil(xend); x++){

						Tile* tile = &tileDict[valueMap[y][x]];
					
						if (!tile->animated) 
								textureID = static_cast<uint8_t>(squirrel(x,y, 0, tile->textures.size()-1));
						else
								textureID = static_cast<uint8_t>((time / tile->frameTime)) % tile->textures.size();

						//im a fun rando! Uncomment me to see shit flicker.
						//i = std::rand() % tile->textures.size();

						tile->textures[textureID].render(renderer, 
												fvec2(x * cellSize - pos.x + HALFSW - halfCS, 
														y * cellSize - pos.y + HALFSH - halfCS));
				}
		}

		//DRAW PLAYER
		//
		
		tileDict[3].textures[0].render(renderer, fvec2(HALFSW - halfCS, HALFSH - halfCS));

		//DRAW ENTITIES
		//
		//DRAW OBJS
}

