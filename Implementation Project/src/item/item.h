#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <vector>
#include "texture/texture.h"

#define CONSUMABLE 0
#define WEAPON 1



#define SWORD				0
#define POTION_RED 	1
#define POTION_GREEN 	2
#define POTION_BLUE 	3

struct GroundItem{
		uint8_t id;
		ivec2 pos;
		uint8_t amount = 1;

}; 

struct Item{
		std::string name;
		uint8_t itemType;
		Texture texture;
		uint8_t maxAmount = 1;
};

extern std::vector<Item> itemDict;

#endif
