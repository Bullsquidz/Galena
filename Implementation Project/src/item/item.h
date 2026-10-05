#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <vector>
#include "texture/texture.h"

#define CONSUMABLE 0
#define WEAPON 1

#define SINGLE 	0
#define STACK 	1


struct GroundItem{
		uint8_t id;
		ivec2 pos;
		uint8_t amount = 1;

};

struct InventoryItem{
		uint8_t id;
		uint8_t amount = 1;
};

struct Item{
		std::string name;
		uint8_t itemType;
		Texture texture;
		bool stack;
};



//When adding items, remember to add it here. 
//MAKE SURE THE ORDER IS CORRECT, OTHERWISE YOU'LL START PLACING ITEMS YOU DONT ACTUALLY WANT.
enum ITEM{
		SWORD,
		RED_POTION,
		GREEN_POTION,
		BLUE_POTION
};

inline std::vector<Item> itemDict = {
		{"Sword", 				WEAPON, 		Texture("sword.png"), 				SINGLE},
		{"Red Potion", 		CONSUMABLE, Texture("potion_red.png"), 		STACK},
		{"Green Potion", 	CONSUMABLE, Texture("potion_green.png"), 	STACK},
		{"Blue Potion", 	CONSUMABLE, Texture("potion_blue.png"), 	STACK}
};
#endif
