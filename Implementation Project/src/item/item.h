#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <vector>
#include "texture/texture.h"

#define CONSUMABLE 0
#define EQUIPMENT 1

#define LEFT_HAND	0
#define RIGHT_HAND	1
#define HEAD		2
#define NECK 		3
#define TORSO 		4
#define LEGS 		5
#define RING_1 		6
#define RING_2 		7

#define SINGLE 	0
#define STACK 	1

struct Item{//What makes up an item
	uint8_t id;
	fvec2 pos;
	uint8_t amount = 1;
	bool justDropped = false; //This is so you dont pick shit up you just dropped lol.
  bool equipped = false;
};

struct ItemENTRY{//How an item is defined in the dictionary
	std::string name;
	uint8_t itemType;
	Texture texture;
	bool stack;
	int8_t equipmentType = -1;
	int8_t healthDelta = 0;
	int8_t strengthDelta = 0;
	int8_t resistanceDelta = 0;

};



//When adding items, remember to add it here. 
//MAKE SURE THE ORDER IS CORRECT, OTHERWISE YOU'LL START PLACING ITEMS YOU DONT ACTUALLY WANT.
//Order should be as dictated by the must be placed in the itemDict the same order as the enum ITEM, otherwise you will have issues with placing items in the game.
enum ITEM{
	SWORD,
	EVIL_SWORD,
	FIRE_WAND,
	WANDERER_MASK,
	WANDERER_BOOTS,
	WANDERER_ROBE,
	RING_OF_STRENGTH,
	RING_OF_TBELL,
	LESSER_RED_POTION,
	LESSER_GREEN_POTION,
	LESSER_BLUE_POTION,
	GREATER_RED_POTION,
	GREATER_GREEN_POTION,
	GREATER_BLUE_POTION
};

//This is the item dictionary, it defines all the items being used within the game. Each item within this vector is assembled by 
//{name, itemType, texture, stack, equipmentType, ((healthDelta, strengthDelta, resistanceDelta)->This section is dependent on the itemType)}
inline std::vector<ItemENTRY> itemDict = {
	{"Sword", 						EQUIPMENT, 	Texture("sword.png"), 						SINGLE, LEFT_HAND,	4},
	{"Evil Sword", 				EQUIPMENT, 	Texture("evilSword.png"), 				SINGLE, LEFT_HAND,	8},
	{"Fire Wand", 				EQUIPMENT, 	Texture("fireWand.png"), 				SINGLE, RIGHT_HAND,	10},

	{"Wanderer Mask", 		EQUIPMENT, 	Texture("wandererMask.png"), 			SINGLE, HEAD,				5,},
	{"Wanderer Boots", 		EQUIPMENT, 	Texture("wandererLeggings.png"), 	SINGLE, LEGS,				0,	1},
	{"Wanderer Robe", 		EQUIPMENT, 	Texture("wandererRobe.png"), 			SINGLE, TORSO,			0,	0,	2},

	//PLEASE FIX THE RINGS, THEY MUST BE IN THE SAME GROUP!
	{"Ring of Strength", 	EQUIPMENT, 	Texture("ringOfStrength.png"), 		SINGLE, RING_1,			0,	7},
	{"Ring of T. Bell", 	EQUIPMENT, 	Texture("ringOfTBell.png"), 			SINGLE, RING_2,			15},

	{"L. Red Potion", 		CONSUMABLE, Texture("potion_red.png"), 		STACK, -1,	15},
	{"L. Green Potion", 	CONSUMABLE, Texture("potion_green.png"), 	STACK, -1,	-15},
	{"L. Blue Potion", 		CONSUMABLE, Texture("potion_blue.png"), 	STACK, -1,	12},
	{"G. Red Potion", 		CONSUMABLE, Texture("potionRed2.png"), 		STACK, -1,	45},
	{"G. Green Potion", 	CONSUMABLE, Texture("potionGreen2.png"), 	STACK, -1,	-45},
	{"G. Blue Potion", 		CONSUMABLE, Texture("potionBlue2.png"), 	STACK, -1,	25},
};
#endif
