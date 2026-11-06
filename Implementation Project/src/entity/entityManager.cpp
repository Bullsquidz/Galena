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
				entity->getEntry()->texture.render(renderer,
								fvec2(entity->getPos().x * cellSize - playerPos.x + HALFSW - halfCS, 
										entity->getPos().y * cellSize - playerPos.y + HALFSH - halfCS));	

		}

	tileDict[3].textures[0].render(renderer, fvec2(HALFSW - halfCS, HALFSH - halfCS));
}

void EntityManager::placeEntity(uint8_t id, fvec2 p){
	Entity e(&entityDict.at(id), p);
	entityList.push_back(e);
}
void EntityManager::placeItem(uint8_t id, fvec2 p, uint8_t amount, bool dropFlag){
		itemList.push_back({id,p,amount, dropFlag});
}


Player* EntityManager::createPlayer(PlayerCreation p){
		
		player = Player(p.name, p.profession, p.attributes);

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

void EntityManager::drawMeleeAttack(SDL_Renderer* renderer, fvec2 pos, double time){
	uint8_t textureID = static_cast<uint64_t>(time / tileDict[3].frameTime) % tileDict[3].textures.size();
	tileDict[3].textures[textureID].render(renderer, 
		fvec2(pos.x * cellSize - pos.x + HALFSW - halfCS, 
		pos.y * cellSize - pos.y + HALFSH - halfCS));//Draws the melee attack animation at the specified position


}

void EntityManager::combat(Entity& entity1, Entity& entity2,SDL_Renderer* renderer, double timeWizard){
	std::string e1 = entity1.getName();
	std::string e2 = entity2.getName();

	entity2.takeDamage(entity1.getDamage());
	//drawMeleeAttack(renderer, entity2.getPos(), timeWizard);//Draws the melee attack animation at the specified position of the entity being attacked

	//Currently is not working, reason is unknown, but the animation is not being drawn on the screen when the player attacks an enemy entity
	//A fix could be
	entity2.drawHitOnSelf(renderer, timeWizard);//Draws the hit animation on the entity being attacked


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
				if (itemList.at(i).justDropped){
						itemList.at(i).justDropped = false;
						continue;
				}

				if (itemList.at(i).pos == player.getTPos()){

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
