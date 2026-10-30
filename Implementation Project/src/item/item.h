#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <vector>
#include "texture/texture.h"

#define CONSUMABLE 0
#define EQUIPMENT 1

#define LEFT_HAND		0
#define RIGHT_HAND	1
#define HEAD				2
#define NECK 				3
#define TORSO 			4
#define LEGS 				5
#define FEET  			6
#define RING_1 			7
#define RING_2 			8

#define SINGLE 	0
#define STACK 	1

struct Item{
		uint8_t id;
		fvec2 pos;
		uint8_t amount = 1;
};

struct ItemENTRY{
		std::string name;
		uint8_t itemType;
		Texture texture;
		bool stack;
		int8_t equipmentType = -1;
		int8_t healthDelta = 0;
};



//When adding items, remember to add it here. 
//MAKE SURE THE ORDER IS CORRECT, OTHERWISE YOU'LL START PLACING ITEMS YOU DONT ACTUALLY WANT.
enum ITEM{
		SWORD,
		RED_POTION,
		GREEN_POTION,
		BLUE_POTION
};

inline std::vector<ItemENTRY> itemDict = {
		{"Sword", 				EQUIPMENT, 	Texture("sword.png"), 				SINGLE, LEFT_HAND,	4},
		{"Red Potion", 		CONSUMABLE, Texture("potion_red.png"), 		STACK, -1,					15},
		{"Green Potion", 	CONSUMABLE, Texture("potion_green.png"), 	STACK, -1,					-15},
		{"Blue Potion", 	CONSUMABLE, Texture("potion_blue.png"), 	STACK, -1,					3}
};
#endif
