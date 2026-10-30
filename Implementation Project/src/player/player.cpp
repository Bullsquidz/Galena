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
						if (selectedItem){
								if (e.key.key == SDLK_W){
										if (selIndex == 0)
												selIndex = inventory.size()-1;
										else 
												selIndex--;
								}else if (e.key.key == SDLK_S){
										if (selIndex == inventory.size()-1)
												selIndex = 0;
										else 
												selIndex++;
								}

								if (e.key.key == SDLK_RETURN){
										Item* curItem = &inventory.at(invIndex);
										ItemENTRY* curItemEntry = &itemDict[curItem->id];
										switch(curItemEntry->itemType){
												case CONSUMABLE: 
														if (selIndex == 0){
														health += curItemEntry->healthDelta;
														if (health > maxHealth)
																health = maxHealth;



														curItem->amount--;
														if (curItem->amount <= 0)
																inventory.erase(inventory.begin() + invIndex);
														}
												break;
												case EQUIPMENT: 
														if (selIndex == 0)
																equipment[curItemEntry->equipmentType] = curItem; break;
										}

										SDL_Log("%d",equipment[LEFT_HAND]->id);

								}

						}else{
								selIndex = 0;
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

						if (e.key.key == SDLK_RETURN)
								selectedItem = !selectedItem;
				}
				else{
						selectedItem = false;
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
				Item* item = &inventory.at(i);
				
				itemDict[item->id].texture.render(renderer, 
								fvec2(windowPos.x + borderSize + selectionOffset, 
										windowPos.y + borderSize  + (i * iconSize)),
								ivec2(iconSize, iconSize));
				
				std::string message = itemDict[item->id].name;


				if (item->amount > 1)
						message = itemDict[item->id].name + " x"+ std::to_string(item->amount);
				


				printText(renderer, message, 
								fvec2(windowPos.x + borderSize + textSize + iconSize + selectionOffset, 
										windowPos.y + borderSize + (i * iconSize) + iconSize/4), 
								textSize);

				for (int j = 0; j < 9; j++){
						if (equipment[j] == item){
								printText(renderer, "*", fvec2(windowPos.x + borderSize,
																						windowPos.y + borderSize + (i * iconSize)), 
																						textSize);
								continue;
						}
				}

				if (invIndex == i){
						SDL_FRect iBorder = {windowPos.x + 2, windowPos.y + (i*iconSize) + 2, windowSize.x - 4, iconSize+2};
						SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF);
						SDL_RenderRect(renderer, &iBorder);
				}
		}

		if (selectedItem){
				fvec2 selectionSize(125,100);
				fvec2 selectionPos(windowPos.x + windowSize.x + borderSize, windowPos.y);
				outline = {selectionPos.x -1, selectionPos.y -1, selectionSize.x + 2, selectionSize.y + 2};
				backRect = {selectionPos.x, selectionPos.y, selectionSize.x, selectionSize.y};
				SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF);
				SDL_RenderFillRect(renderer, &outline);
				SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0xFF);
				SDL_RenderFillRect(renderer, &backRect);

				ItemENTRY* curItem = &itemDict[inventory.at(invIndex).id];
				switch(curItem->itemType){
						case CONSUMABLE: 	printText(renderer, "Consume", fvec2(selectionPos.x + borderSize,selectionPos.y + borderSize), textSize); break;
						case EQUIPMENT: 			printText(renderer, "Equip", fvec2(selectionPos.x + borderSize,selectionPos.y + borderSize), textSize); break;
				}
				printText(renderer, "Drop", fvec2(selectionPos.x + borderSize, selectionPos.y + borderSize + textSize), textSize);

				for (int i = 0; i < 2; i++){
						if (selIndex == i){
								SDL_FRect iBorder = {selectionPos.x + 2, selectionPos.y + (i*textSize) + 2, selectionSize.x - 4, textSize+2};
								SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF);
								SDL_RenderRect(renderer, &iBorder);
						}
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
