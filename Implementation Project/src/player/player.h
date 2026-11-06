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
#include <cstdint>
#include <limits>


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
struct PlayerSaveData {
		int tileX;
		int tileY;
		std::string playerName;
		Profession profession;
		Attributes attributes;
		std::vector<Item> inventory;
		uint32_t gold = 0;
};

class Player : public Entity{
		public:
				Player(std::string n, Profession p, Attributes a){ 
						name = n;
						profession = p;
						attributes = a;

						maxHealth = 5 * attributes.vitality;
						health = maxHealth;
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
				uint8_t getDamage() { return attributes.strength; }
				std::vector<Item> inventory;

				uint32_t getGold() const { return gold; }
				void addGold(uint32_t amount);
				bool buyItem(uint8_t itemId, uint16_t price);

				PlayerSaveData getSaveData() const;
				void loadSaveData(const PlayerSaveData& data);

				void setCharacter(
						const std::string& playerName,
						Profession p,
						Attributes a
				);

		private:
				//Class shit
				std::string name = "DANI";
				Profession profession;
				Attributes attributes;

				//Inventory shit
				bool inInventory = false;
				uint8_t invIndex = 0;

				bool selectedItem = false;
				uint8_t selIndex = 0;
				uint32_t gold = 0;
};

#endif