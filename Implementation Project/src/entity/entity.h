#ifndef ENTITY_H
#define ENTITY_H

#include <string>
#include "item/item.h"
#include "essentials/HELL.h"
#include "texture/textureTown.h"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <vector>

struct EntityENTRY{
	std::string name;
	Texture texture;
	uint8_t maxHealth;
	uint8_t damage;
	uint8_t speed;
	uint8_t vision = 0;

	std::vector<Item*> possibleDrops = {};
	Item* dedicatedDrop = nullptr;
};

class Entity{
	public:

		Entity(EntityENTRY *e, fvec2 p = {0,0}) { 
			entry = e; 
			if (p.x != 0 || p.y != 0) 
				setPos(p);

			//vision = e->vision;
			damage = e->damage;
			health = e->maxHealth;
			maxHealth = health;
		}
		Entity() : entry(nullptr) {}
		fvec2 getPos() { return pos; }
		fvec2 getTPos() { return fvec2(pos.x / cellSize, pos.y / cellSize);}
		void setPos(fvec2 p) { pos = curPos = nxtPos = p; }

		ivec2& getDir(){ return dir; }
		void setDir(ivec2 d) { dir = d; }
		
		void setTargetPosition() {
			nxtPos.x = pos.x + (cellSize * dir.x);
			nxtPos.y = pos.y + (cellSize * dir.y);
		}
		void lerpPos(double t) {
			pos.x = std::lerp(curPos.x, nxtPos.x, t);
			pos.y = std::lerp(curPos.y, nxtPos.y, t);
	
			if (t == 1){
				setPos(pos);
			}
		}

		void takeDamage(uint8_t damage){
			if (damage > health)
				health = 0;
			else
				health -= damage;

		}
		uint8_t getHealth() { return health; }
		uint8_t getMaxHealth() { return maxHealth; }
		virtual uint8_t getDamage() { return damage; }
		virtual std::string getName() const {return entry->name;}
		EntityENTRY* getEntry() { return entry; }
		void kill() { dead = true; }
		bool isDead() { return dead; }

		bool meleeOccured=false;

		//PATHFINDING shit
		bool isSawPlayer() { return sawPlayer;}
		void seenPlayer() { sawPlayer = true;}
		void setPATHTargetPosition(fvec2 p) { nxtPos = p; }
		void stepTile(ivec2 d){
				curPos = pos;
				nxtPos = fvec2(d.x * cellSize, d.y* cellSize);
						//d;//fvec2(pos.x + d.x, pos.y + d.y);
				//dir = d;
		}

		uint8_t vision = 10;
	protected:

		int health;
		int maxHealth;
		bool dead = false;

		ivec2 dir;
		fvec2 pos;
		fvec2 curPos;
		fvec2 nxtPos;

		//Inventory shit
		//Item equipment[8] = {NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL};
		int equipment[8] = {-1,-1,-1,-1,-1,-1,-1,-1};//There was a bug I found that causes the whole system to fail if a new sword was picked up of the same type as the one you already have equipped
	private:
		bool sawPlayer = false;
		EntityENTRY* entry = nullptr;
		uint8_t damage;
		uint8_t resistance = 1;





};




enum ENTITY{
	TEST_DUMMY,
	SPIDER,
	MERCHANT
};

inline std::vector<EntityENTRY> entityDict = {
	{"Test Dummy", Texture("testDummy.png"), 	15, 0, 0},
	{"Spider", Texture("spider.png"), 				15, 5, 1, 10},
	{"Merchant", Texture("merchant.png"),	   100, 0, 0,}
};

class Player;

struct ShopItem {
	uint8_t itemId;
	uint16_t price;
};

class NPC {
	public:
		NPC(
			std::string name,
			uint8_t entityId,
			ivec2 pos,
			std::vector<std::string> dialogue = {}
		);

		void addItemForSale(uint8_t itemId, uint16_t price);

		bool isAdjacentTo(ivec2 playerTile) const;

		void interact();
		void close();

		bool isOpen() const { return open; }

		bool purchase(Player& player, std::size_t stockIndex);

		void drawUI(
			SDL_Renderer* renderer,
			uint32_t playerGold
		) const;

		ivec2 getPosition() const { return pos; }
		uint8_t getEntityId() const { return entityId; }

	private:
		std::string name;
		uint8_t entityId;
		ivec2 pos;

		std::vector<std::string> dialogue;
		std::vector<ShopItem> stock;

		std::size_t dialogueIndex = 0;
		std::string statusMessage;

		bool open = false;
};


#endif
