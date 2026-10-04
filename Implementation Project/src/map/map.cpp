#include "map.h"
#include <utility>

Map::Map(){
}

ivec2 Map::checkMovementBounds(ivec2 pos, ivec2 dir){
		ivec2 targetPos((pos.x / cellSize) + dir.x, (pos.y / cellSize) + dir.y);
		if (!tileDict[valueMap[targetPos.y][targetPos.x]].passable)
				return ivec2(0,0);
		
		for (int i = 0; i < entityList.size(); i++){
				if (entityList.at(i).pos == targetPos){

						//DAMAGE THE DUDE
						//
						if (entityList.at(i).health <= 1)
								entityList.erase(entityList.begin() + i);
						else
								entityList.at(i).health -= 1;


						return ivec2(0,0);
				}
		}
		for (const NPC& npc : npcList){
				if (npc.getPosition() == targetPos)
						return ivec2(0,0);
		}

		return dir;
}

void Map::placeItem(uint8_t id, ivec2 p, uint8_t amount){
		itemList.push_back({id,p,amount});
}

void Map::placeEntity(uint8_t id, ivec2 p){
		entityList.push_back({id, entityDict.at(id).maxHealth, p});
}

void Map::placeNPC(NPC npc){
		npcList.push_back(std::move(npc));
}

NPC* Map::getNearbyNPC(ivec2 playerTile){
		for (NPC& npc : npcList){
				if (npc.isAdjacentTo(playerTile))
						return &npc;
		}
		return nullptr;
}

MapSaveData Map::getSaveData() const{
		return {itemList};
}

void Map::loadSaveData(const MapSaveData& data){
		itemList.clear();
		for (const GroundItem& item : data.groundItems){
				if (item.id < itemDict.size() && item.amount > 0 &&
						item.pos.x >= 0 && item.pos.x < mapSize &&
						item.pos.y >= 0 && item.pos.y < mapSize)
						itemList.push_back(item);
		}
}

//Squirrel Noise! it can be use produce the same random number for that position!
//Kinda sick actually, obviously napped but it was by far more simpler than using
//a completely new 2D uint4 array for just the variation that each tile can appear as.
uint32_t squirrel(int x, int y, int min, int max){
		uint32_t v = static_cast<uint32_t>(x) * 0x1f1f1f1f ^ static_cast<uint32_t>(y) * 0x5d5d5d5d ^ 0;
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
								textureID = static_cast<uint64_t>(time / tile->frameTime) % tile->textures.size();

						//im a fun rando! Uncomment me to see shit flicker.
						//i = std::rand() % tile->textures.size();
						tile->textures[textureID].render(renderer, 
												fvec2(x * cellSize - pos.x + HALFSW - halfCS, 
														y * cellSize - pos.y + HALFSH - halfCS));
				}
		}

		//DRAW OBJS
		for (int i = 0; i < itemList.size(); i++){
				Item* item = &itemDict[itemList.at(i).id];
				item->texture.render(renderer,
								fvec2(itemList.at(i).pos.x * cellSize - pos.x + HALFSW - halfCS, 
										itemList.at(i).pos.y * cellSize - pos.y + HALFSH - halfCS));	
		}
		
		//DRAW ENTITIES
		for (int i = 0; i < entityList.size(); i++){
				EntityPROP* entity = &entityDict[entityList.at(i).id];
				entity->texture.render(renderer,
								fvec2(entityList.at(i).pos.x * cellSize - pos.x + HALFSW - halfCS, 
										entityList.at(i).pos.y * cellSize - pos.y + HALFSH - halfCS));	

		}
		for (const NPC& npc : npcList){
				uint8_t entityId = npc.getEntityId();
				if (entityId >= entityDict.size())
						continue;
				ivec2 npcPos = npc.getPosition();
				entityDict[entityId].texture.render(renderer,
						fvec2(npcPos.x * cellSize - pos.x + HALFSW - halfCS,
								npcPos.y * cellSize - pos.y + HALFSH - halfCS));
		}

		
		//DRAW PLAYER
		tileDict[3].textures[0].render(renderer, fvec2(HALFSW - halfCS, HALFSH - halfCS));





}

