#ifndef PLAYER_H
#define PLAYER_H

#include "essentials/HELL.h"
#include <SDL3/SDL.h>
#include <cmath>
#include <complex>
#include <istream>
#include <vector>
#include "item/item.h"
#include "font/font.h"
#include "essentials/timeWizard.h"
#include "entity/entity.h"
#include "ui/ui.h"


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

						setMaxHealth();
						health = maxHealth / 2;
				};
				Player();
				void input(SDL_Event e);



				//InventoryRelated
				void drawInventory(SDL_Renderer* renderer);
				void drawUI(SDL_Renderer* renderer);
				void debugUI(SDL_Renderer* renderer);
				bool inventoryOpen() { return inInventory; }
				
				//Movement Related 
				std::string getName() const override { return name; }

				//Combat Related
				uint8_t getDamage() override {
						uint8_t total = attributes.strength;
						if (equipment[HEAD] != nullptr) 	total += itemDict[equipment[HEAD]->id].strengthDelta;
						if (equipment[NECK] != nullptr)  	total += itemDict[equipment[NECK]->id].strengthDelta;
						if (equipment[TORSO] != nullptr) 	total += itemDict[equipment[TORSO]->id].strengthDelta;
						if (equipment[LEGS] != nullptr) 	total += itemDict[equipment[LEGS]->id].strengthDelta;
						if (equipment[RING_1] != nullptr) total += itemDict[equipment[RING_1]->id].strengthDelta;
						if (equipment[RING_2] != nullptr) total += itemDict[equipment[RING_2]->id].strengthDelta;



						if (equipment[LEFT_HAND] != nullptr) 
								total *= itemDict[equipment[LEFT_HAND]->id].healthDelta * 0.5;
						else
								total *= 0.5;
						return total;
				}

				void setMaxHealth(){
						maxHealth = 5 * attributes.vitality;
						if (equipment[HEAD] != nullptr) maxHealth += itemDict[equipment[HEAD]->id].healthDelta;
						if (equipment[NECK] != nullptr) maxHealth += itemDict[equipment[NECK]->id].healthDelta;
						if (equipment[TORSO] != nullptr) maxHealth += itemDict[equipment[TORSO]->id].healthDelta;
						if (equipment[LEGS] != nullptr) maxHealth += itemDict[equipment[LEGS]->id].healthDelta;
						if (equipment[RING_1] != nullptr) maxHealth += itemDict[equipment[RING_1]->id].healthDelta;
						if (equipment[RING_2] != nullptr) maxHealth += itemDict[equipment[RING_2]->id].healthDelta;

						if (health > maxHealth)
								health = maxHealth;
				}

				std::vector<Item> inventory;
				Item* itemToDrop() { return droppingItem; }
				void dropSaidItem() { droppingItem = nullptr; 
						inventory.erase(inventory.begin() + droppingItemIndex); }


		private:
				//Class shit
				std::string name = "DANI";
				Profession profession;
				Attributes attributes;


				
				bool inInventory = false;
				uint8_t invIndex = 0;

				Item* droppingItem = nullptr;
				uint8_t droppingItemIndex = 0;

				bool selectedItem = false;
				uint8_t selIndex = 0;
};



extern int level;

#endif
