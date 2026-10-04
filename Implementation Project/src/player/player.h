#ifndef PLAYER_H
#define PLAYER_H

#include "essentials/HELL.h"
#include <SDL3/SDL.h>
#include <cmath>
#include <vector>
#include "item/item.h"
#include "font/font.h"

struct PlayerSaveData{
			int tileX;
			int tileY;
			std::string playerName;
			Class playerClass;
			Attributes attributes;
			std::vector<InventoryItem> inventory;
			uint32_t gold = 0;
};

class Player{
		public:
				Player();
				void setCharacter(const std::string& name, Class c, Attributes a);
				ivec2 inputMovement();
				bool movement(double deltaTime, ivec2 dir);
				bool addPos(float xa, float xb, float ya, float yb, double t);
				void setTPos(int x, int y);
				fvec2 getPos();
				ivec2 getTPos();
				bool inventoryOpen() { return inInventory;}

				//InventoryRelated
				//
				void addItemToInventory(std::vector<GroundItem>* items);
				void drawInventory(SDL_Renderer* renderer);
				bool buyItem(uint8_t itemId, uint16_t price);
				uint32_t getGold() const { return gold; }
				void addGold(uint32_t amount);
				//SaveData
				PlayerSaveData getSaveData() const;
				void loadSaveData(const PlayerSaveData& data);
		private:
				fvec2 pos;
				ivec2 tPos;

				//SaveData
				std::string playerName = "Player";
				Class playerClass = Warrior;
				Attributes attributes;
				uint32_t gold = 0;

				//Movementshit
				float xa, xb, ya, yb;
				double t = 0;

				states state = states::IDLE;


				//Class shit
				//


				bool inInventory = false;
				std::vector<InventoryItem> inventory;
};

#endif
