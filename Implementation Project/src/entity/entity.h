#ifndef ENTITY_H
#define ENTITY_H

#include <string>
#include "item/item.h"
#include "essentials/HELL.h"
#include "texture/textureTown.h"

struct Entity{
		uint8_t id;
		uint8_t health;
		ivec2 pos;
};


struct EntityPROP{
		std::string name;
		Texture texture;
		uint8_t maxHealth;
		uint8_t damage;
		uint8_t speed; //I WANT ENTITIES TO MOVE AT DIFFERENT PACES IN THE FUTURE. FOR NOW, 0 FOR STATIC ENTITIES, 1 FOR MOVING ENTITIES.

		std::vector<InventoryItem*> possibleDrops = {};
		InventoryItem* dedicatedDrop = nullptr;
};

enum ENTITY{
		TEST_DUMMY
};

inline std::vector<EntityPROP> entityDict = {
		{"Test Dummy", Texture("testDummy.png"), 15, 0, 0}
};

#endif
