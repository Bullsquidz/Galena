#include "item/item.h"

std::vector<Item> itemDict = {
		{"Sword", 			WEAPON, 		Texture("sword.png"), 				SINGLE},
		{"Red Potion", 	CONSUMABLE, Texture("potion_red.png"), 		STACK},
		{"Green Potion", 	CONSUMABLE, Texture("potion_green.png"), 	STACK},
		{"Blue Potion", 	CONSUMABLE, Texture("potion_blue.png"), 	STACK}
};

