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
#include <cstdint>
#include <limits>

#include "ui/ui.h"


enum PLAYERACTION{//Player Actions Possible
	NONE,
	EXAMINE
};

enum Profession{//Classes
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
	uint8_t intelligence = 0;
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

class EntityManager;

class Player : public Entity{
	public:
		Player(std::string n, Profession p, Attributes a) {
			name = n;
			profession = p;
			attributes = a;

			// setMaxHealth() reads health, so initialize it first.
			health = 0;
			setMaxHealth();
			health = maxHealth / 2;
		}

		Player();

		void input(SDL_Event e);

		// Inventory and UI
		void drawInventory(SDL_Renderer* renderer);
		void drawUI(SDL_Renderer* renderer);
		void debugUI(SDL_Renderer* renderer);

		bool inventoryOpen() {
			return inInventory;
		}

		std::vector<Item> inventory;

		Item* itemToDrop() {
			return droppingItem;
		}

		void dropSaidItem() {
			droppingItem = nullptr;
			inventory.erase(inventory.begin() + droppingItemIndex);
		}

		// Player identity
		std::string getName() const override {
			return name;
		}

		// Combat: preserve the equipment-based calculation.
		uint8_t getDamage() override {
			uint8_t total = attributes.strength;

			if (equipment[HEAD] != -1)
				total += itemDict[equipment[HEAD]].strengthDelta;

			if (equipment[NECK] != -1)
				total += itemDict[equipment[NECK]].strengthDelta;

			if (equipment[TORSO] != -1)
				total += itemDict[equipment[TORSO]].strengthDelta;

			if (equipment[LEGS] != -1)
				total += itemDict[equipment[LEGS]].strengthDelta;

			if (equipment[RING_1] != -1)
				total += itemDict[equipment[RING_1]].strengthDelta;

			if (equipment[RING_2] != -1)
				total += itemDict[equipment[RING_2]].strengthDelta;

			if (equipment[LEFT_HAND] != -1)
				total *=
				itemDict[equipment[LEFT_HAND]].healthDelta * 0.5;
			else
				total *= 0.5;

			return total;
		}

		int getLeftHandWeapon(){
			return equipment[LEFT_HAND];
		}
		int getRightHandWeapon() {
			return equipment[RIGHT_HAND];
		}

		int getLeftHandDamage(){//For the melee attack section
			return itemDict[equipment[LEFT_HAND]].healthDelta;
		}

		int getRightHandDamage(){//For the ranged attack section
			return itemDict[equipment[RIGHT_HAND]].healthDelta;
		}


	


		void setMaxHealth(){
			maxHealth = 5 * attributes.vitality;

			if (equipment[HEAD] != -1)
				maxHealth += itemDict[equipment[HEAD]].healthDelta;

			if (equipment[NECK] != -1)
				maxHealth += itemDict[equipment[NECK]].healthDelta;

			if (equipment[TORSO] != -1)
				maxHealth += itemDict[equipment[TORSO]].healthDelta;

			if (equipment[LEGS] != -1)
				maxHealth += itemDict[equipment[LEGS]].healthDelta;

			if (equipment[RING_1] != -1)
				maxHealth += itemDict[equipment[RING_1]].healthDelta;

			if (equipment[RING_2] != -1)
				maxHealth += itemDict[equipment[RING_2]].healthDelta;

			if (health > maxHealth)
				health = maxHealth;
		}

		//Currency and shopping
		uint32_t getGold() const {
			return gold;
		}
		std::vector<Item> inventory;
		Item* itemToDrop() { 
			return dropPending ? &droppingItem : nullptr;//needed to return a pointer to the item to drop
		 }

		void dropSaidItem() { 
			 if (!dropPending)
				return;

			//goes to the dropped item index and erases it specifically
			if (droppingItemIndex < inventory.size()) {
				inventory.erase(inventory.begin() + droppingItemIndex);
			}

			dropPending = false;
		
		}


		//Needed for item drop fix
		Item droppingItem{};
		std::size_t droppingItemIndex = 0;
		bool dropPending = false;
		

		void addGold(uint32_t amount);
		bool buyItem(uint8_t itemId, uint16_t price);

		// Save/load snapshots
		PlayerSaveData getSaveData() const;
		void loadSaveData(const PlayerSaveData& data);

		void setCharacter(
			const std::string& playerName,
			Profession p,
			Attributes a
		);

		// Sidearm attack
		bool SideArmAttackUIShow = false;
		bool SideArmAttack = false;
		std::string SideArmAimDirection = "North";

		void DrawRangedAttackUI(SDL_Renderer* renderer);

		// Attribute getters
		int getIntelligence() {
			return attributes.intelligence;
		}

		int getResistance() {
			return attributes.resistance;
		}

		int getAgility() {
			return attributes.agility;
		}

		int getStrength() {
			return attributes.strength;
		}

		int getVitality() {
			return attributes.vitality;
		}

private:
	// Character data
	std::string name = "DANI";
	Profession profession;
	Attributes attributes;

		

	Item* droppingItem = nullptr;
	uint8_t droppingItemIndex = 0;

	bool selectedItem = false;
	uint8_t selIndex = 0;

	// Currency
	uint32_t gold = 0;
};

#endif
