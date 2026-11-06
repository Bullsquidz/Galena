#ifndef ENTITYMANAGER_H
#define ENTITYMANAGER_H

#include "entity/entity.h"
#include "player/player.h"
#include "creation/characterCreation.h"

struct MapSaveData {
		std::vector<Item> groundItems;
};

class EntityManager{
		public:
				void draw(SDL_Renderer* renderer, fvec2 playerPos);
				void placeEntity(uint8_t id, fvec2 p);
				void placeItem(uint8_t id, fvec2 p, uint8_t amount = 1);
				Player* createPlayer(PlayerCreation p);
				bool isPlayerTurn() { return playerTurn; }
				void rotateTurn() { playerTurn = !playerTurn; 
						deathCollector(); 
						findItemToAddToInventory();
				}

				void moveEntities();
				Entity* checkEntityBounds(fvec2 pos, ivec2& dir);

				//Combat Related
				void combat(Entity& entity1, Entity& entity2);
				void deathCollector();
				void findItemToAddToInventory();
				MapSaveData getSaveData() const;
				void loadSaveData(
						const MapSaveData& data,
						int mapSize
				);
				void clearFloor();

		private:
				Player player;
				bool playerTurn = true;
				std::vector<Entity> entityList;
				std::vector<Item> itemList;
};


#endif
