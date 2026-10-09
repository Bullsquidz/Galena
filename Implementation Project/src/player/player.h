#ifndef PLAYER_H
#define PLAYER_H

#include "essentials/HELL.h"
#include <SDL3/SDL.h>
#include <cmath>
#include <string>
#include <vector>
#include "item/item.h"
#include "font/font.h"
#include "essentials/timeWizard.h"
#include "entity/entity.h"


enum PLAYERACTION{
		NONE,
		EXAMINE
};

enum Class{
		Warrior,
		Thief,
		Mage,
};

class Player : public Entity{
		public:
				Player(uint8_t v, uint8_t s, uint8_t r, uint8_t a){ 
						vitality=(v);
						maxHealth = 5 * vitality;
						health = maxHealth;
						strength=(s); 
						resistance=(r); 
						agility=(a);
				};
				Player();
				void input();



				//InventoryRelated
				void drawInventory(SDL_Renderer* renderer);
				void drawUI(SDL_Renderer* renderer);
				bool inventoryOpen() { return inInventory; }
				
				//Movement Related 
				std::string getName() const override { return name; }

				//Combat Related
				uint8_t getDamage() { return strength; }
				std::vector<Item> inventory;

				//Character related
				//
				void setCharacter(const std::string& name, Class c, Attributes a);
				const std::string& getName() const { return playerName; }
				Class              getPlayerClass() const { return playerClass; }
				Attributes         getAttributes()  const { return attributes; }


				//InventoryRelated
				//
				void addItemToInventory(Item items);
		private:
				//Class shit
				std::string name = "DANI";
				Class       playerClass = Warrior;
				Attributes  attributes;
				bool inInventory = false;
				uint8_t vitality = 0;
				uint8_t strength = 0;
				uint8_t resistance = 0;
				uint8_t agility = 0;
};

#endif
