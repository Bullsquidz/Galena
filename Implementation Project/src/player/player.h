#ifndef PLAYER_H
#define PLAYER_H

#include "essentials/HELL.h"
#include <SDL3/SDL.h>
#include <cmath>
#include <istream>
#include <vector>
#include "item/item.h"
#include "font/font.h"
#include "essentials/timeWizard.h"
#include "entity/entity.h"


enum PLAYERACTION{
		NONE,
		EXAMINE
};

enum Profession{
		Warrior,
		Thief,
		Mage,
};

inline const std::string professionToString(Profession p){
		switch (p){
				case Warrior: return "Warrior";
				case Thief: return "Thief";
				case Mage: return "Mage";
				default: 	return "Unknown";
		}
}

struct Attributes{
		uint8_t vitality = 0;
		uint8_t strength = 0;
		uint8_t resistance = 0;
		uint8_t agility = 0;
};

class Player : public Entity{
		public:
				Player(std::string n, Profession p, Attributes a){ 
						name = n;
						profession = p;
						attributes = a;

						maxHealth = 5 * attributes.vitality;
						health = maxHealth / 2;
				};
				Player();
				void input(SDL_Event e);



				//InventoryRelated
				void drawInventory(SDL_Renderer* renderer);
				void drawUI(SDL_Renderer* renderer);
				bool inventoryOpen() { return inInventory; }
				
				//Movement Related 
				std::string getName() const override { return name; }

				//Combat Related
				uint8_t getDamage() override {
						uint8_t total = attributes.strength;
						if (equipment[LEFT_HAND] != nullptr)
								total += itemDict[equipment[LEFT_HAND]->id].healthDelta;
						return total;
				}
				std::vector<Item> inventory;

		private:
				//Class shit
				std::string name = "DANI";
				Profession profession;
				Attributes attributes;


				
				bool inInventory = false;
				uint8_t invIndex = 0;

				bool selectedItem = false;
				uint8_t selIndex = 0;
};

#endif
