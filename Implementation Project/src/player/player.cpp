#include "player.h"

Player::Player(){
		pos.x = 0;
		pos.y = 0;
		tPos.x = 0;
		tPos.y = 0;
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

ivec2 Player::inputMovement(){

		const bool *key = SDL_GetKeyboardState(NULL);

		ivec2 dir(0,0);
		
		if (key[SDL_SCANCODE_D]) dir.x += 1;
		if (key[SDL_SCANCODE_A]) dir.x -= 1;
		if (key[SDL_SCANCODE_W]) dir.y -= 1;
		if (key[SDL_SCANCODE_S]) dir.y += 1;
		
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


						if (!itemDict[groundItem.id].stack){
								inventory.push_back({groundItem.id, groundItem.amount});
								SDL_Log("Picked up %s <NewItem>", itemDict[groundItem.id].name.c_str());
						}
						else{
								for (int i = 0; i < inventory.size(); i++){
										if (inventory.at(i).id == groundItem.id){
												inventory.at(i).amount += groundItem.amount;
												SDL_Log("Picked up %s <Existing>", itemDict[groundItem.id].name.c_str());

												break;
										}
								}

								inventory.push_back({groundItem.id, groundItem.amount});
								SDL_Log("Picked up %s <NewItem>", itemDict[groundItem.id].name.c_str());
						}

						items->erase(items->begin() + i);
				}

				//SDL_Log("%s : <%d %d>", itemDict[items->at(i).id].name.c_str(), items->at(i).pos.x, items->at(i).pos.y);
		}
		//SDL_Log("PLAYER <%d %d>\n\n\n", tPos.x / cellSize, tPos.y/ cellSize);
}
