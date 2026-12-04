#include "entity/entityManager.h"
#include "map/map.h"

void EntityManager::draw(SDL_Renderer* renderer, fvec2 playerPos){
		//This function draws all entities and items on the map in accordance to the player's position
	//fvec2 tracks the player's position and draws all entities and items relative to that position.
	for (int i = 0; i < itemList.size(); i++){//Draws the items on the ground which were placed via game.cpp
		ItemENTRY* item = &itemDict[itemList.at(i).id];
		item->texture.render(renderer,
			fvec2(itemList.at(i).pos.x * cellSize - playerPos.x + HALFSW - halfCS, 
			itemList.at(i).pos.y * cellSize - playerPos.y + HALFSH - halfCS));	
	}

	for (int i = 0; i < entityList.size(); i++){//Draws all entities on map besides the player
		Entity* entity = &entityList.at(i);
		entity->getEntry()->texture.render(renderer,
			fvec2(entity->getPos().x * cellSize - playerPos.x + HALFSW - halfCS, 
			entity->getPos().y * cellSize - playerPos.y + HALFSH - halfCS));
		
		DrawEnemyEntityHealthBar(renderer, entity, playerPos);
		
	}

	// For the container class
		for (Container& c : containerList){
        	//if (c.isLooted())
          //  	continue;

        	ivec2 tp = c.getTilePos();
       		fvec2 screenPos(tp.x * cellSize - playerPos.x + HALFSW - halfCS,
                        tp.y * cellSize - playerPos.y + HALFSH - halfCS);
        	c.draw(renderer, screenPos);
    	}


	tileDict[3].textures[0].render(renderer, fvec2(HALFSW - halfCS, HALFSH - halfCS));
}

void EntityManager::placeEntity(uint8_t id, fvec2 p){//Places an entity on the map, just like the dummy
	Entity e(&entityDict.at(id), p);
	entityList.push_back(e);
}
void EntityManager::placeItem(uint8_t id, fvec2 p, uint8_t amount, bool dropFlag){
				//Places an item on the ground, this goes with the itemList vector
	itemList.push_back({id,p,amount, dropFlag});
}

// Places the container 
void EntityManager::placeContainer(uint8_t type, ivec2 cellPos){
    containerList.emplace_back(type, cellPos);
}
// Checks if it has been bumped into comtainer
Container* EntityManager::checkContainerBounds(fvec2 pos, ivec2& dir){
    fvec2 targetPos((pos.x / cellSize) + dir.x, (pos.y / cellSize) + dir.y);

    for (Container& c : containerList){
        //if (c.isLooted())
        //    continue;

        ivec2 tp = c.getTilePos();
        if (static_cast<int>(targetPos.x) == tp.x &&
            static_cast<int>(targetPos.y) == tp.y){
            dir = ivec2(0, 0);      // block movement (like an impassable tile)
            return &c;
        }
    }
    return nullptr;
}
Player* EntityManager::createPlayer(PlayerCreation p){//Creates the player object
	
	player = Player(p.name, p.profession, p.attributes);

	return &player;
}


double t = 0;
void EntityManager::moveEntities(){//This function is control of the movement of all entities and their turn order
	if (t >= 1)
		t = 1;

	for (int i = 0; i < entityList.size(); i++){
		entityList.at(i).lerpPos(t);
	}
	player.lerpPos(t);
		
	if (t == 1){
		rotateTurn();
		t = 0;}
	else{
		t += deltaTime * 5;}

}

void EntityManager::rotateTurn(Map* map){
	playerTurn = !playerTurn; 
	
	if (!playerTurn){//IF ITS NOW ENEMY TURN. TRY TO MAKE MOVE
			//So Its currently pretty bugged, Unsure why they dont simply follow the path given but yk. Its just gonna be commented out for the time being. I also accidentally been working on the main
			//branch, so i kinda need to since its a game breaking bug rn.
			
			if (map == nullptr){
					SDL_Log("Enemy turn and no map is given. WTF? go fix me!");
					return;
			}

			for(int i = 0; i < entityList.size(); i++){
					if (entityList.at(i).getEntry()->speed <= 0 ) continue;
					//SDL_Log("\nENTITY %d!",i);

							ivec2 t(static_cast<int>(player.getTPos().x), static_cast<int>(player.getTPos().y));
							t.x -= static_cast<int>(entityList.at(i).getPos().x);
							t.y -= static_cast<int>(entityList.at(i).getPos().y);

							if (t.x * t.x + t.y * t.y > 80) continue;



					if (auto path = FINDPATH(*map, entityList.at(i).getPos(), player.getTPos()); !path.empty()){
							if (path.size() <= 2){
									player.takeDamage(entityList.at(i).getDamage());
									continue;
							}
						
							fvec2 targetPos(static_cast<float>(path[1].x), static_cast<float>(path[1].y));
							entityList.at(i).setPATHTargetPosition(targetPos);
					}
			}

					
	}

	deathCollector(); 
	findItemToAddToInventory();
}

Entity* EntityManager::checkEntityBounds(fvec2 pos, ivec2& dir){//This function checks if an entity is in the path of another entity
	fvec2 targetPos((pos.x / cellSize) + dir.x, (pos.y / cellSize) + dir.y);
	for (int i = 0; i < entityList.size(); i++){
		if (entityList.at(i).getPos() == targetPos){
			dir = ivec2(0,0);
			return &entityList.at(i);
		}
	}

	return nullptr;
}

void EntityManager::combat(Entity& entity1, Entity& entity2){//Melee Combat System between entities, enttiy1 attacks entity2
	std::string e1 = entity1.getName();
	std::string e2 = entity2.getName();

	entity2.meleeOccured=true;//Implemented for the sake of sound

	entity2.takeDamage(entity1.getDamage());


	if (entity2.getHealth() <= 0){
		SDL_Log("%s died!", e2.c_str());
		entity2.kill();
	}
	
	SDL_Log("%s strikes %s <%d>", e1.c_str(), e2.c_str(), entity2.getHealth());
}

void EntityManager::deathCollector(){//When an entity dies, this function removes them from the entity List																			
	std::vector<int> dead = {};
	for(int i = 0; i < entityList.size(); i++){
		if (entityList.at(i).isDead())
			dead.push_back(i);
	}

	for (int i = 0; i < dead.size(); i++){
		entityList.erase(entityList.begin() + dead.at(i));
	}
}



void EntityManager:: RangedSingleAttack(fvec2 playerPos,ivec2 dir, std::string direction, uint8_t damage){//Draws the attack for the ranged weapon
	//Player position is in pixels.
    //Entity positions are stored in tile coordinates.
    float playerTileX = playerPos.x/cellSize;
    float playerTileY = playerPos.y/cellSize;

    Entity* closestEnemy=nullptr;
    float closestDistance=INFINITY;//INFINITY is used find the in the direction, dir, chosen by player

    //Maximum attack distance based upon the UI's rectangle
    float maxRange=0;

    if (direction == "North" || direction == "South")
        maxRange = HALFSH / cellSize;//half of Screen Height divided by cell size
    else if (direction == "East" || direction == "West")
        maxRange = HALFSW / cellSize;//Half of Screen Width divided by cell size
    else
        return;

    //Loop through all entities on the map to fidn the closest enemy
    for (Entity& entity:entityList){

        if (entity.isDead())//Ignore dead entities
            continue;

        fvec2 enemyPos = entity.getPos();//Grabs the position of the entity

        float distance = -1;//Set the distance to -1 by default

        //Check above the player
        if (direction == "North"){
			//evaluates if the enemy is in the same column as the player
            if (std::round(enemyPos.x) != std::round(playerTileX))
                continue;
            distance = playerTileY - enemyPos.y;
        }

        //Check below the player
        else if (direction == "South"){
			//evaluates if the enemy is in the same column as the player
            if (std::round(enemyPos.x) != std::round(playerTileX))
                continue;
            distance = enemyPos.y - playerTileY;
        }

        //Check to the right of the player
        else if (direction == "East"){
			//evaluates if the enemy is in the same row as the player
            if (std::round(enemyPos.y) != std::round(playerTileY))
                continue;
            distance = enemyPos.x - playerTileX;
        }

        //Check to the left of the player
        else if (direction == "West"){
			//evaluates if the enemy is in the same row as the player
            if (std::round(enemyPos.y) != std::round(playerTileY))
                continue;
            distance = playerTileX - enemyPos.x;
        }

        //Ignore the outside of the attacks range
        if (distance <= 0 || distance > maxRange)
            continue;

        //sets the closest enemy to the one that is closest to the player
        if (distance<closestDistance){
            closestDistance = distance;
            closestEnemy = &entity;
        }
    }

    // Only damage the closest enemy
    if (closestEnemy != nullptr){

        closestEnemy->takeDamage(damage);

        SDL_Log(
            "%s hit %s! Remaining Health: %d",//Tells terminal that the player has been hit
            player.getName().c_str(),
            closestEnemy->getName().c_str(),
            closestEnemy->getHealth()
        );

        // Kill the enemy if its health reaches zero
        if (closestEnemy->getHealth() <= 0){
            closestEnemy->kill();

            SDL_Log(
                "%s has been defeated!",//Tells the terminal that the enemy has been killed
                closestEnemy->getName().c_str()
            );
        }
    }
	

}


void EntityManager::DrawEnemyEntityHealthBar(SDL_Renderer* renderer, Entity* entity, fvec2 playerPos){//Draws the health bar for an entity
	fvec2 pos = entity->getPos();

	//Calculate the position of the health bar relative to the player
	pos.x = pos.x * cellSize - playerPos.x + HALFSW -halfCS;//
	pos.y = pos.y * cellSize - playerPos.y + HALFSH -halfCS;

	//If there is no static casted towards float, the health bar just prestos to nothingness

	SDL_FRect backRect = {pos.x, pos.y - 10, static_cast<float>(cellSize), 5};
	SDL_SetRenderDrawColor(renderer, 0,0,0,255);//Draws the black background for the healthbar
	SDL_RenderFillRect(renderer, &backRect);

	float healthPercent = (entity->getHealth()) / static_cast<float>(entity->getMaxHealth());
											//    Entities current health/max health
	SDL_FRect healthRect = {pos.x + 1, pos.y - 9, (static_cast<float>(cellSize) - 2) * healthPercent, 3};
	SDL_SetRenderDrawColor(renderer, 255,0,0,255);//Sets the color of the healthbar to red
	SDL_RenderFillRect(renderer, &healthRect);//Fills the healthbar based off of the percentage of the entity's health from healthPercent calculation
}

void EntityManager::findItemToAddToInventory(){//This function checks to see if the player is standing on top of an item

	for (int i = 0; i < itemList.size(); i++){//Used to prevent the player from picking up an item they just dropped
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
MapSaveData EntityManager::getSaveData() const {
	return {itemList};
}

void EntityManager::loadSaveData( const MapSaveData& data, int mapSize) {
	itemList.clear();

	for (const Item& item : data.groundItems) {
		if (item.id < itemDict.size() &&
			item.amount > 0 &&
			item.pos.x >= 0 &&
			item.pos.x < mapSize &&
			item.pos.y >= 0 &&
			item.pos.y < mapSize) {
			itemList.push_back(item);
		}
	}
}
void EntityManager::clearFloor() {
	entityList.clear();
	itemList.clear();
	containerList.clear();
}
