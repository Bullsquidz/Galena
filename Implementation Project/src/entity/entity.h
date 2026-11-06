#ifndef ENTITY_H
#define ENTITY_H

#include <string>
#include "item/item.h"
#include "essentials/HELL.h"
#include "texture/textureTown.h"
#include <cmath>
#include <algorithm>

struct EntityENTRY{
	std::string name;
	Texture texture;
	uint8_t maxHealth;
	uint8_t damage;
	uint8_t speed; 

	std::vector<Item*> possibleDrops = {};
	Item* dedicatedDrop = nullptr;
};

class Entity{
	public:

		Entity(EntityENTRY *e, fvec2 p = {0,0}) { 
			entry = e; 
			if (p.x != 0 || p.y != 0) 
				setPos(p);

			health = e->maxHealth;
			maxHealth = health;
		}
		Entity() : entry(nullptr) {}
		fvec2 getPos() { return pos; }
		void setPos(fvec2 p) { pos = curPos = nxtPos = p; }

		ivec2& 	getDir()					{ return dir; }
		void 		setDir(ivec2 d) 	{ dir = d; }
		
		void setTargetPosition() {
			nxtPos.x = pos.x + (cellSize * dir.x);
			nxtPos.y = pos.y + (cellSize * dir.y);
		}
		void lerpPos(double t) {
			t=std::clamp(t,0.0,1.0);
			pos.x = std::lerp(curPos.x, nxtPos.x, t);
			pos.y = std::lerp(curPos.y, nxtPos.y, t);
	
			if (t >= 1){
				setPos(pos);
			}
		}
	


		//Deals with when the user takes damage from an enemy entity
		bool getIsHit() { return isHit; }
		void setIsHit(bool hit) { isHit = hit; }

		
		void drawHitOnSelf(SDL_Renderer* renderer, double time){
			uint8_t textureID = static_cast<uint64_t>(time / tileDict[4].frameTime) % tileDict[4].textures.size();
			tileDict[4].textures[textureID].render(renderer, 
				fvec2(pos.x * cellSize - pos.x + HALFSW - halfCS, 
				pos.y * cellSize - pos.y + HALFSH - halfCS));
		}


		void takeDamage(uint8_t damage){
			if (damage > health)
				health = 0;
			else
				health -= damage;

		}
		uint8_t getHealth() { return health; }
		virtual uint8_t getDamage() const { return damage; }

		virtual std::string getName() const {return entry->name;}
		EntityENTRY* getEntry() { return entry; }
		void kill() { dead = true; }
		bool isDead() { return dead; }
	protected:

		int health;
		int maxHealth;
		bool dead = false;
		bool isHit = false;


		ivec2 dir;
		fvec2 pos;
		fvec2 curPos;
		fvec2 nxtPos;
	private:
		EntityENTRY* entry = nullptr;
		uint8_t damage = 1;
		uint8_t resistance = 1;
};




enum ENTITY{
		TEST_DUMMY
};

inline std::vector<EntityENTRY> entityDict = {
		{"Test Dummy", Texture("testDummy.png"), 15, 0, 0}
};



#endif
