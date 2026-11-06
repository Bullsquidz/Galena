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
#include <unordered_map>


enum PLAYERACTION{
		NONE,
		EXAMINE
};

//Connects the Player Class to Entity, Sharing itself with it
class Player : public Entity{
	public:



		bool addPos(float xa, float xb, float ya, float yb, double t);
		void setTPos(int x, int y);
		fvec2 getPos();
		ivec2 getTPos();

		Player(uint8_t v, uint8_t s, uint8_t r, uint8_t a,fvec2 p){ 
			vitality=(v);
			maxHealth = 5 * vitality;
			health = maxHealth;
			strength=(s); 
			resistance=(r); 
			agility=(a);
			setPos(p);

		};
		Player();
		void input();



		//InventoryRelated
		void drawInventory(SDL_Renderer* renderer);
		// void drawAttackTable(SDL_Renderer* renderer);
		void drawUI(SDL_Renderer* renderer);
		bool inventoryOpen() { return inInventory; }
		// bool attackMenuOpen(){ return attackMenu; }
		
	

		//Combat Related
		uint8_t getDamage() const override{ return strength; }
		std::vector<Item> inventory;

		//Character related
		//
		
		void setCharacter(const std::string& name, std::string c, std::unordered_map<std::string, int> a);
		
		std::string getName() const override{ return name; }
		
		const std::string getPlayerClass(){ return playerClass; }
		
		
		const std::unordered_map<std::string, int> getAttributes(){ return attributes; }
		void updateStats();

		//InventoryRelated
		//
		void addItemToInventory(Item items);
	private:

			

		//Positions
		 ivec2 tPos;


		//Class shit
		std::string name = "DANI";
		std::string playerClass = "Warrior";
		std::unordered_map<std::string, int> attributes;
		bool inInventory = false;
		//bool attackMenu = false;
		// std::unordered_map<std::string, std::string> attackOptions;
		uint8_t vitality = 0;
		uint8_t strength = 0;
		uint8_t resistance = 0;
		uint8_t agility = 0;
};



extern int level;

#endif
