#include "entity/entityManager.h"

void EntityManager::draw(SDL_Renderer* renderer, fvec2 playerPos){
		for (int i = 0; i < itemList.size(); i++){
			ItemENTRY* item = &itemDict[itemList.at(i).id];
			item->texture.render(renderer,
							fvec2(itemList.at(i).pos.x * cellSize - playerPos.x + HALFSW - halfCS, 
									itemList.at(i).pos.y * cellSize - playerPos.y + HALFSH - halfCS));	
		}

		for (int i = 0; i < entityList.size(); i++){
			Entity* entity = &entityList.at(i);
				//EntityENTRY* entityPROP = &entityDict[entity->id];
			entity->getEntry()->texture.render(renderer,
			fvec2(entity->getPos().x * cellSize - playerPos.x + HALFSW - halfCS, 
			entity->getPos().y * cellSize - playerPos.y + HALFSH - halfCS));	

		}
		// For the container class
		for (Container& c : containerList){
        	if (c.isLooted())
            	continue;

        	ivec2 tp = c.getTilePos();
       		fvec2 screenPos(tp.x * cellSize - playerPos.x + HALFSW - halfCS,
                        tp.y * cellSize - playerPos.y + HALFSH - halfCS);
        	c.draw(renderer, screenPos);
    	}

	tileDict[3].textures[0].render(renderer, fvec2(HALFSW - halfCS, HALFSH - halfCS));
}

void EntityManager::placeEntity(uint8_t id, fvec2 p){
	Entity e(&entityDict.at(id), p);
	entityList.push_back(e);
}
void EntityManager::placeItem(uint8_t id, fvec2 p, uint8_t amount){
	itemList.push_back({id,p,amount});
}
// Places the container 
void EntityManager::placeContainer(uint8_t type, ivec2 cellPos){
    containerList.emplace_back(type, cellPos);
}
// Checks if it has been bumped into comtainer
Container* EntityManager::checkContainerBounds(fvec2 pos, ivec2& dir){
    fvec2 targetPos((pos.x / cellSize) + dir.x, (pos.y / cellSize) + dir.y);

    for (Container& c : containerList){
        if (c.isLooted())
            continue;

        ivec2 tp = c.getTilePos();
        if (static_cast<int>(targetPos.x) == tp.x &&
            static_cast<int>(targetPos.y) == tp.y){
            dir = ivec2(0, 0);      // block movement (like an impassable tile)
            return &c;
        }
    }
    return nullptr;
}


Player* EntityManager::createPlayer(uint8_t v, uint8_t s, uint8_t r, uint8_t a, fvec2 p){
	player = Player(v,s,r,a,p);
	return &player;
}


double t = 0;
void EntityManager::moveEntities(){
	//SDL_Log("Before move: x=%f y=%f", player.getPos().x, player.getPos().y);
	
	
	if (t >= 1.0)
		t = 1.0;

	for (int i = 0; i < entityList.size(); i++){
		entityList.at(i).lerpPos(t);
	}
	player.lerpPos(t);
	//SDL_Log("After move: x=%f y=%f", player.getPos().x, player.getPos().y);
	
	if (t >= 1.0){
		t=0.0;
		rotateTurn();
		
	}else
		t += deltaTime * 5;
}

Entity* EntityManager::checkEntityBounds(fvec2 pos, ivec2& dir){
		fvec2 targetPos((pos.x / cellSize) + dir.x, (pos.y / cellSize) + dir.y);
		for (int i = 0; i < entityList.size(); i++){
			if (entityList.at(i).getPos() == targetPos){
				dir = ivec2(0,0);
				return &entityList.at(i);
			}
		}
		return nullptr;
}

void EntityManager::combat(Entity& entity1, Entity& entity2){
	std::string e1 = entity1.getName();
	std::string e2 = entity2.getName();

	entity2.takeDamage(entity1.getDamage());

	if (entity2.getHealth() <= 0){
		SDL_Log("%s died!", e2.c_str());
		entity2.kill();
	}
	
	SDL_Log("%s strikes %s <%d>", e1.c_str(), e2.c_str(), entity2.getHealth());
}

void EntityManager::deathCollector(){																			
	std::vector<int> dead = {};
	for(int i = 0; i < entityList.size(); i++){
		if (entityList.at(i).isDead())
			dead.push_back(i);
	}

	for (int i = 0; i < dead.size(); i++){
		entityList.erase(entityList.begin() + dead.at(i));
	}
}

void EntityManager::findItemToAddToInventory(){
	for (int i = 0; i < itemList.size(); i++){
		if (itemList.at(i).pos == player.getPos() / cellSize){


		Item groundItem = itemList.at(i);
		if (itemDict[groundItem.id].stack){
			for (int j = 0; j < player.inventory.size(); j++){
				if (player.inventory.at(j).id == groundItem.id){
					player.inventory.at(j).amount += groundItem.amount;
					SDL_Log("Picked up %s <Existing>", itemDict[groundItem.id].name.c_str());
					itemList.erase(itemList.begin() + i);
					return;
				}
			}

		}
		
			player.inventory.push_back({groundItem.id, groundItem.amount});
			SDL_Log("Picked up %s <NewItem>", itemDict[groundItem.id].name.c_str());

			itemList.erase(itemList.begin() + i);
		}

			//SDL_Log("%s : <%d %d>", itemDict[items->at(i).id].name.c_str(), items->at(i).pos.x, items->at(i).pos.y);
	}
	//SDL_Log("PLAYER <%d %d>\n\n\n", tPos.x / cellSize, tPos.y/ cellSize);

}
