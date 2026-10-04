#include "player.h"
#include "essentials/HELL.h"

Player::Player(){
		pos.x = 0;
		pos.y = 0;
		tPos.x = 0;
		tPos.y = 0;
}
void Player::setCharacter(const std::string& name, Class c, Attributes a){
		playerName  = name;
		playerClass = c;
		attributes  = a;
}
bool Player::addPos(float xa, float xb, float ya, float yb, double t){
		pos.x = std::lerp(xa, xb, t);
		pos.y = std::lerp(ya, yb, t);
		
		if (pos.x == xb && pos.y == yb){
				tPos.x = pos.x;
				tPos.y = pos.y;
				return true;
		} else {
				//SDL_Log("%f, %f", pos.x, pos.y);
				return false;
		}
}

void Player::drawInventory(SDL_Renderer* renderer){

		fvec2 windowPos(50, 325);
		fvec2 windowSize(400,150);

		float borderSize = 4;
		float textSize = 16;


		SDL_FRect backRect = {windowPos.x, windowPos.y, windowSize.x, windowSize.y};
		SDL_RenderFillRect(renderer, &backRect);

		for (int i = 0; i < inventory.size(); i++){
				InventoryItem item = inventory.at(i);
				
		
				
				itemDict[item.id].texture.render(renderer, 
								fvec2(windowPos.x + borderSize, 
										windowPos.y + borderSize  + (i * textSize)),
								ivec2(textSize, textSize));
				




				std::string message = itemDict[item.id].name;
				if (item.amount > 1)
						message = itemDict[item.id].name + " x"+ std::to_string(item.amount);
				


				printText(renderer, message, 
								fvec2(windowPos.x + borderSize + textSize, 
										windowPos.y + borderSize + (i * textSize)), 
								textSize);
		}

}


ivec2 Player::inputMovement(){

		const bool *key = SDL_GetKeyboardState(NULL);

		ivec2 dir(0,0);
	
		if (!inInventory){
				if (key[SDL_SCANCODE_D]) dir.x += 1;
				if (key[SDL_SCANCODE_A]) dir.x -= 1;
				if (key[SDL_SCANCODE_W]) dir.y -= 1;
				if (key[SDL_SCANCODE_S]) dir.y += 1;
		}

		if (!inInventory && key[SDL_SCANCODE_TAB]) inInventory = true;
		if (inInventory && key[SDL_SCANCODE_ESCAPE]) inInventory = false;


		return dir;
}
bool Player::movement(double deltaTime, ivec2 dir){
		if (state == states::IDLE){
				if (dir.x == 0 && dir.y == 0)
						return false;

				//SDL_Log("STARTING TO MOVE");
				
				xa = pos.x; 
				xb = xa + static_cast<float>(dir.x * cellSize);
				ya = pos.y; 
				yb = ya + static_cast<float>(dir.y * cellSize);
				t = deltaTime * 5;

				state = states::MOVING;
		}

		if (state == states::MOVING){
				if (t >= 0.99f){
						addPos(xa,xb,ya,yb,1);
						state = states::IDLE;

						return true;
				}

				addPos(xa,xb,ya,yb,t);
				t += deltaTime * 5;
		}

		return false;
}


void Player::setTPos(int x, int y){
		tPos.x = x;
		tPos.y = y;
		pos.x = tPos.x;
		pos.y = tPos.y;
}

fvec2 Player::getPos(){
		return pos;
}

ivec2 Player::getTPos(){ return tPos; }



void Player::addItemToInventory(std::vector<GroundItem>* items){

		for (int i = 0; i < items->size(); i++){
				if (items->at(i).pos.x == tPos.x / cellSize &&
								items->at(i).pos.y == tPos.y / cellSize){
						GroundItem groundItem = items->at(i);


						if (itemDict[groundItem.id].stack){
								for (int i = 0; i < inventory.size(); i++){
										if (inventory.at(i).id == groundItem.id){
												inventory.at(i).amount += groundItem.amount;
												SDL_Log("Picked up %s <Existing>", itemDict[groundItem.id].name.c_str());
												items->erase(items->begin() + i);
												return;
										}
								}

						}
						
						inventory.push_back({groundItem.id, groundItem.amount});
						SDL_Log("Picked up %s <NewItem>", itemDict[groundItem.id].name.c_str());

						items->erase(items->begin() + i);
				}

				//SDL_Log("%s : <%d %d>", itemDict[items->at(i).id].name.c_str(), items->at(i).pos.x, items->at(i).pos.y);
		}
		//SDL_Log("PLAYER <%d %d>\n\n\n", tPos.x / cellSize, tPos.y/ cellSize);
}

bool Player::buyItem(uint8_t itemId, uint16_t price){
		if (itemId >= itemDict.size() || gold < price)
				return false;

		if (itemDict[itemId].stack){
				for (InventoryItem& inventoryItem : inventory){
						if (inventoryItem.id == itemId){
								if (inventoryItem.amount == UINT8_MAX)
										return false;
								inventoryItem.amount += 1;
								gold -= price;
								return true;
						}
				}
		}

		inventory.push_back({itemId, 1});
		gold -= price;
		return true;
}

void Player::addGold(uint32_t amount){
		if (amount > UINT32_MAX - gold)
				gold = UINT32_MAX;
		else
				gold += amount;
}

PlayerSaveData Player::getSaveData() const {
    return {
        tPos.x / cellSize,
        tPos.y / cellSize,
		playerName,
        playerClass,
        attributes,
        inventory,
        gold
    };
}

void Player::loadSaveData(const PlayerSaveData& data) {
	playerName = data.playerName;
    playerClass = data.playerClass;
    attributes = data.attributes;
    inventory = data.inventory;
    gold = data.gold;
    setTPos(data.tileX * cellSize, data.tileY * cellSize);
}
