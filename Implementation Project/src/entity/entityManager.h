#ifndef ENTITYMANAGER_H
#define ENTITYMANAGER_H

#include "entity/entity.h"
#include "player/player.h"
#include "creation/characterCreation.h"
#include "tile/container.h"

#define DROPPED 1

class EntityManager{
	public:
		void draw(SDL_Renderer* renderer, fvec2 playerPos);
		void placeEntity(uint8_t id, fvec2 p);
		void placeItem(uint8_t id, fvec2 p, uint8_t amount = 1, bool dropFlag = false);
		void placeContainer(uint8_t type, ivec2 cellPos);  // Added line to place container
		Player* createPlayer(PlayerCreation p);
		bool isPlayerTurn() { return playerTurn; }
		void rotateTurn() { playerTurn = !playerTurn; 
			deathCollector(); 
			findItemToAddToInventory();
		}
		
		//void RangedSingleAttack(fvec2 playerPos, std::string direction, uint8_t damage);
		//void EntityManager:: RangedSingleAttack(fvec2 playerPos,ivec2 dir, std::string direction, uint8_t damage)
		void RangedSingleAttack(fvec2 playerPos,ivec2 dir, std::string direction, uint8_t damage);

		void DrawEnemyEntityHealthBar(SDL_Renderer* renderer, Entity* entity, fvec2 playerPos);

		void moveEntities();
		Entity* checkEntityBounds(fvec2 pos, ivec2& dir);

		Container* checkContainerBounds(fvec2 pos, ivec2& dir);  // Added line to check container bounds
		//Combat Related
		void combat(Entity& entity1, Entity& entity2);
		void deathCollector();
		void findItemToAddToInventory();

		std::vector<Entity> entityList;//Needed to check the status of each entity so made public

	private:
		Player player;
		bool playerTurn = true;
		
		std::vector<Item> itemList;
		std::vector<Container> containerList;  // Added line to check container lest
};


#endif
