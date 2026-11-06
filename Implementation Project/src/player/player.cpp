#include "player.h"
#include "essentials/HELL.h"


Player::Player(){//Base Player location
	pos.x = 0;
	pos.y = 0;

}

//When the user presses a button while inventory is closed that allows the user to interact with the game
void Player::input(){
		const bool *key = SDL_GetKeyboardState(NULL);
		dir = ivec2(0,0);

		if (!inInventory){
			if (key[SDL_SCANCODE_D]) dir.x += 1;//Moves the character down
			if (key[SDL_SCANCODE_A]) dir.x -= 1;//Moves the character Left
			if (key[SDL_SCANCODE_W]) dir.y -= 1;//Moves the character Up
			if (key[SDL_SCANCODE_S]) dir.y += 1;//Moves the character down
		}

		if (!inInventory && key[SDL_SCANCODE_TAB]) inInventory = true;
		if (inInventory && key[SDL_SCANCODE_ESCAPE]) inInventory = false;

		// if (!attackMenu && key[SDL_SCANCODE_E] && !inInventory) attackMenu=true;
		// if (attackMenu && key[SDL_SCANCODE_ESCAPE]) attackMenu=false;


}

void Player::updateStats(){//updates the stats of the player
	std::unordered_map<std::string, int> a=getAttributes();
	//{{"vitality", 10}, {"strength", 8}, {"resistance", 7}, {"agility", 3}};
	vitality=a.at("vitality");
	maxHealth=vitality*3;

	strength=a.at("strength");
	resistance=a.at("resistance");
	agility=a.at("agility");

	SDL_Log("Player Stats");
	SDL_Log("______________");
	SDL_Log("Max Health: %d",maxHealth);
	SDL_Log("Vitality: %d",vitality);
	SDL_Log("Strength: %d",strength);
	SDL_Log("Resistance: %d", resistance);
	SDL_Log("Agility: %d",agility);

	
	// attackOptions["testing"]="Testing AttackOptions";

}


//Assigns the player their name, class, and attributes
void Player::setCharacter(const std::string& name,std::string c, std::unordered_map<std::string, int> a){
	this->name  = name;
	playerClass = c;
	attributes  = a;
	updateStats();
}

//Updates the users location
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

//Updates the users location across the screen and interface
void Player::setTPos(int x, int y){
	tPos.x = x;
    tPos.y = y;


	//Player is part fo Entity so it shares it's location with the entity.h
    Entity::setPos(fvec2(static_cast<float>(x),static_cast<float>(y)));
}

fvec2 Player::getPos(){//Grabs users grid location
	return Entity::getPos();
}
ivec2 Player::getTPos(){ return tPos; }//Grabs the users graphical grid location



//Draws the inventory as well as the items present within it
void Player::drawInventory(SDL_Renderer* renderer){//Inventory Creation

	float borderSize = 4;
	float textSize = 16;
	float iconSize = 32;

	fvec2 windowSize(400,iconSize * 10);
	fvec2 windowPos(SCREENWIDTH/2 - windowSize.x/2, SCREENHEIGHT - 200 - windowSize.y);



	SDL_FRect outline = 	{windowPos.x - 1, windowPos.y - 1, windowSize.x + 2, windowSize.y + 2};
	SDL_FRect backRect = 	{windowPos.x, windowPos.y, windowSize.x, windowSize.y};
	SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF);
	SDL_RenderFillRect(renderer, &outline);
	SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0xFF);
	SDL_RenderFillRect(renderer, &backRect);

	for (int i = 0; i < inventory.size(); i++){
		Item item = inventory.at(i);
		
		itemDict[item.id].texture.render(renderer, 
		fvec2(windowPos.x + borderSize, windowPos.y + borderSize  + (i * iconSize)),
		ivec2(iconSize, iconSize));

		std::string message = itemDict[item.id].name;
		if (item.amount > 1)
			message = itemDict[item.id].name + " x"+ std::to_string(item.amount);
		


			printText(renderer, message, 
			fvec2(windowPos.x + borderSize + textSize + iconSize, windowPos.y + borderSize + (i * iconSize) + iconSize/4), textSize);
	}

}

// void Player::drawAttackTable(SDL_Renderer* renderer){
// 	float borderSize = 4;
// 	float textSize = 16;
// 	float iconSize = 32;

// 	fvec2 windowSize(400,iconSize * 10);
// 	fvec2 windowPos(SCREENWIDTH/2 - windowSize.x/2, SCREENHEIGHT - 200 - windowSize.y);



// 	SDL_FRect outline = 	{windowPos.x - 1, windowPos.y - 1, windowSize.x + 2, windowSize.y + 2};
// 	SDL_FRect backRect = 	{windowPos.x, windowPos.y, windowSize.x, windowSize.y};
// 	SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF);
// 	SDL_RenderFillRect(renderer, &outline);
// 	SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0xFF);
// 	SDL_RenderFillRect(renderer, &backRect);

// 	//Populates table with variables from attackOptions stored in playerAttacks
// 	for(const auto& [key, value] : attackOptions){
// 		printText(renderer, key, fvec2(windowPos.x + borderSize + textSize + iconSize, windowPos.y + borderSize + (iconSize * 0.5) + iconSize/4), textSize);
// 	}
	
// }



//Draws the visuals that will appear on the front of the users screen as an overlay like healthbar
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
