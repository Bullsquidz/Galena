#ifndef PLAYER_H
#define PLAYER_H

#include "essentials/HELL.h"
#include <SDL3/SDL.h>
#include <cmath>
#include <string>
#include <vector>
#include "item/item.h"
#include "font/font.h"

class Player{
		public:
				Player();
				ivec2 inputMovement();
				bool movement(double deltaTime, ivec2 dir);
				bool addPos(float xa, float xb, float ya, float yb, double t);
				void setTPos(int x, int y);
				fvec2 getPos();
				ivec2 getTPos();
				bool inventoryOpen() { return inInventory;}

				//Character related
				//
				void setCharacter(const std::string& name, Class c, Attributes a);
				const std::string& getName() const { return playerName; }
				Class              getPlayerClass() const { return playerClass; }
				Attributes         getAttributes()  const { return attributes; }


				//InventoryRelated
				//
				void addItemToInventory(std::vector<GroundItem>* items);
				void drawInventory(SDL_Renderer* renderer);
		private:
				fvec2 pos;
				ivec2 tPos;
			
				//Movementshit
				float xa, xb, ya, yb;
				double t = 0;

				states state = states::IDLE;


				//Class shit
				//
				std::string playerName  = "Doe";
				Class       playerClass = Warrior;
				Attributes  attributes;


				bool inInventory = false;
				std::vector<InventoryItem> inventory;
};

#endif
