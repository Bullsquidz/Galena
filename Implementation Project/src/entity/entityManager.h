#ifndef ENTITYMANAGER_H
#define ENTITYMANAGER_H

#include "entity/entity.h"
#include "player/player.h"
#include "creation/characterCreation.h"

#define DROPPED 1

class EntityManager{
		public:
				void draw(SDL_Renderer* renderer, fvec2 playerPos);
				void placeEntity(uint8_t id, fvec2 p);
				void placeItem(uint8_t id, fvec2 p, uint8_t amount = 1, bool dropFlag = false);
				Player* createPlayer(PlayerCreation p);
				bool isPlayerTurn() { return playerTurn; }
				void rotateTurn() { playerTurn = !playerTurn; 
						deathCollector(); 
						findItemToAddToInventory();
				}

		Player* getPlayer(){//Retrieves the player class
			return &player;
		}

		//Needed to see if the entity is being hit
		std::vector<Entity>& getEntityList(){ return entityList; }
		
		void moveEntities();
		Entity* checkEntityBounds(fvec2 pos, ivec2& dir);

		//Combat Related
		void drawMeleeAttack(SDL_Renderer* renderer, fvec2 pos, double time);
		void combat(Entity& entity1, Entity& entity2, SDL_Renderer* renderer, double timeWizard);
		void deathCollector();
		void findItemToAddToInventory();
	private:
		Player player;
		bool playerTurn = true;
		
		std::vector<Entity> entityList;
		std::vector<Item> itemList;
};


#endif
