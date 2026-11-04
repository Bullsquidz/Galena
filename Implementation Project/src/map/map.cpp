#include "map.h"
#include <utility>

Map::Map(){
}

bool Map::checkTileBounds(fvec2 pos, ivec2& dir){
		ivec2 targetPos((pos.x / cellSize) + dir.x, (pos.y / cellSize) + dir.y);
		for (const NPC& npc : npcList) {
				if (npc.getPosition() == targetPos) {
						dir = ivec2(0, 0);
						return true;
				}
		}
		if (!tileDict[valueMap[targetPos.y][targetPos.x]].passable){
				dir = ivec2(0,0);
				return true;
		}
		
		return false;
}

//Squirrel Noise! it can be use produce the same random number for that position!
//Kinda sick actually, far more simpler than using a completely new 2D uint4 array 
//	for just the variation that each tile can appear as.
//SNIPPET: http://eiserloh.net/noise/SquirrelNoise5.hpp
//Updated to follow SquirrelNoise5.
uint32_t squirrel(int x, int y, int min, int max){

		uint32_t v = static_cast<uint32_t>(x);
		v *= 0xd2a80a3f;
		v += static_cast<uint32_t>(y);
		v ^= (v >> 9);
		v += 0xa884f197;
		v ^= (v >> 11);
		v *= 0x6C736F4B;
		v ^= (v >> 13);
		v += 0xB79F3ABB;
		v ^= (v >> 15);
		v *= 0x1b56c4f5;
		v ^= (v >> 17);

		uint32_t range = (static_cast<uint32_t>(max) - static_cast<uint32_t>(min)) + 1;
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
								textureID = static_cast<uint64_t>(time / tile->frameTime) % tile->textures.size();

						//im a fun rando! Uncomment me to see shit flicker.
						//i = std::rand() % tile->textures.size();
						tile->textures[textureID].render(renderer, 
												fvec2(x * cellSize - pos.x + HALFSW - halfCS, 
														y * cellSize - pos.y + HALFSH - halfCS));
				}
		}
		drawNPCs(renderer, pos);
}
void Map::placeNPC(NPC npc) {
		npcList.push_back(std::move(npc));
}

NPC* Map::getNearbyNPC(ivec2 playerTile) {
		for (NPC& npc : npcList) {
				if (npc.isAdjacentTo(playerTile))
						return &npc;
		}

		return nullptr;
}

NPC* Map::getOpenNPC() {
		for (NPC& npc : npcList) {
				if (npc.isOpen())
						return &npc;
		}

		return nullptr;
}

void Map::drawNPCs(
		SDL_Renderer* renderer,
		fvec2 playerPos
) const {
		for (const NPC& npc : npcList) {
				const uint8_t entityId = npc.getEntityId();

				if (entityId >= entityDict.size())
						continue;

				const ivec2 npcPos = npc.getPosition();

				entityDict[entityId].texture.render(
						renderer,
						fvec2(
								npcPos.x * cellSize -
										playerPos.x + HALFSW - halfCS,
								npcPos.y * cellSize -
										playerPos.y + HALFSH - halfCS
						)
				);
		}
}

void Map::drawNPCUI(
		SDL_Renderer* renderer,
		uint32_t playerGold
) const {
		for (const NPC& npc : npcList)
				npc.drawUI(renderer, playerGold);
}

