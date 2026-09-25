#ifndef ITEM_H
#define ITEM_H

#include <string>
#include "texture/texture.h"

struct Item{
		std::string name;
		Texture texture;
		uint8_t amount = 1;
		uint8_t maxAmount = 1;
}

Item itemDict[] = {
};

struct Weapon : Item{
		uint8_t damage;

}

#endif
