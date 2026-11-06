#include "player.h"


Player::Player(){
		pos.x = 0;
		pos.y = 0;
}

void Player::input(SDL_Event e){
		const bool *key = SDL_GetKeyboardState(NULL);
		dir = ivec2(0,0);

		if (!inInventory){
				if (key[SDL_SCANCODE_D]) dir.x += 1;
				if (key[SDL_SCANCODE_A]) dir.x -= 1;
				if (key[SDL_SCANCODE_W]) dir.y -= 1;
				if (key[SDL_SCANCODE_S]) dir.y += 1;
		}

		if (e.type == SDL_EVENT_KEY_DOWN){
				if (e.key.key == SDLK_TAB)
						inInventory = !inInventory;

				if (inInventory){
						
						if (e.key.key == SDLK_W){
								if (invIndex == 0)
										invIndex = inventory.size()-1;
								else 
										invIndex--;
						}else if (e.key.key == SDLK_S){
								if (invIndex == inventory.size()-1)
										invIndex = 0;
								else 
										invIndex++;
						}
				}

		}

}

void Player::drawInventory(SDL_Renderer* renderer){

		float selectionOffset = 8;
		float borderSize = 4;
		float textSize = 16;
		float iconSize = 32;

		fvec2 windowSize(400,iconSize * 10);
		fvec2 windowPos(SCREENWIDTH / 2 - windowSize.x / 2, SCREENHEIGHT - 200 - windowSize.y);

		SDL_FRect outline = 	{windowPos.x - 1, windowPos.y - 1, windowSize.x + 2, windowSize.y + 2};
		SDL_FRect backRect = 	{windowPos.x, windowPos.y, windowSize.x, windowSize.y};
		SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF);
		SDL_RenderFillRect(renderer, &outline);
		SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0xFF);
		SDL_RenderFillRect(renderer, &backRect);

		for (int i = 0; i < inventory.size(); i++){
				Item item = inventory.at(i);
				
				itemDict[item.id].texture.render(renderer, 
								fvec2(windowPos.x + borderSize + selectionOffset, 
										windowPos.y + borderSize  + (i * iconSize)),
								ivec2(iconSize, iconSize));
				
				std::string message = itemDict[item.id].name;


				if (item.amount > 1)
						message = itemDict[item.id].name + " x"+ std::to_string(item.amount);
				


				printText(renderer, message, 
								fvec2(windowPos.x + borderSize + textSize + iconSize + selectionOffset, 
										windowPos.y + borderSize + (i * iconSize) + iconSize/4), 
								textSize);


				/*if (invIndex == i)
						printText(renderer, "*", fvec2(windowPos.x + borderSize,
																						windowPos.y + borderSize + (i * iconSize)), 
																						textSize);*/

				if (invIndex == i){
						SDL_FRect iBorder = {windowPos.x + 2, windowPos.y + (i*iconSize) + 2, windowSize.x - 4, iconSize+2};
						SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF);
						SDL_RenderRect(renderer, &iBorder);
				}

		}

}

void Player::drawUI(SDL_Renderer* renderer){
		int textSize = 8;
		float padding = 8;

		fvec2 healthBarPos(5, SCREENHEIGHT - 20);
		fvec2 healthBarSize(textSize * (maxHealth + 2) + padding, textSize + padding);
		std::string msg = "H ";
		for (int i = 0; i < maxHealth; i++){
				if (i <= health)
						msg += "o";
				else
						msg += ".";
		}
		SDL_FRect outline = 	{healthBarPos.x - 1, healthBarPos.y - 1, healthBarSize.x + 2, healthBarSize.y + 2};
		SDL_FRect backRect = 	{healthBarPos.x, healthBarPos.y , healthBarSize.x, healthBarSize.y};
		SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF);
		SDL_RenderFillRect(renderer, &outline);
		SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0xFF);
		SDL_RenderFillRect(renderer, &backRect);

		printText(renderer, msg, fvec2(healthBarPos.x + padding/2, healthBarPos.y + padding/2), 8);
}
bool Player::buyItem(uint8_t itemId, uint16_t price) {
		if (itemId >= itemDict.size() || gold < price)
				return false;

		if (itemDict[itemId].stack) {
				for (Item& inventoryItem : inventory) {
						if (inventoryItem.id == itemId) {
								if (inventoryItem.amount ==
										std::numeric_limits<uint8_t>::max())
										return false;

								++inventoryItem.amount;
								gold -= price;
								return true;
						}
				}
		}

		inventory.push_back({itemId, fvec2(0, 0), 1});
		gold -= price;
		return true;
}

void Player::addGold(uint32_t amount) {
		const uint32_t maximum =
				std::numeric_limits<uint32_t>::max();

		if (amount > maximum - gold)
				gold = maximum;
		else
				gold += amount;
}
PlayerSaveData Player::getSaveData() const {
		return {
				static_cast<int>(pos.x / cellSize),
				static_cast<int>(pos.y / cellSize),
				name,
				profession,
				attributes,
				inventory,
				//gold
		};
}

void Player::loadSaveData(const PlayerSaveData& data) {
		name = data.playerName;
		profession = data.profession;
		attributes = data.attributes;
		inventory = data.inventory;
		//gold = data.gold;

		setPos(fvec2(
				data.tileX * cellSize,
				data.tileY * cellSize
		));
}

void Player::setCharacter(
		const std::string& playerName,
		Profession p,
		Attributes a
) {
		name = playerName;
		profession = p;
		attributes = a;
}
