#ifndef ENTITY_H
#define ENTITY_H

#include <string>
#include "item/item.h"
#include "essentials/HELL.h"
#include "texture/textureTown.h"

class Player;

struct Entity{
		uint8_t id;
		uint8_t health;
		ivec2 pos;
};

struct ShopItem{
		uint8_t itemId;
		uint16_t price;
};

class NPC{
		public:
				NPC(std::string name, uint8_t entityId, ivec2 pos,
						std::vector<std::string> dialogue = {});

				void addItemForSale(uint8_t itemId, uint16_t price);
				bool isAdjacentTo(ivec2 playerTile) const;
				void interact();
				void close();
				bool isOpen() const { return open; }
				bool purchase(Player& player, size_t stockIndex);
				void drawUI(SDL_Renderer* renderer, uint32_t playerGold) const;
				ivec2 getPosition() const { return pos; }
				uint8_t getEntityId() const { return entityId; }

		private:
				std::string name;
				uint8_t entityId;
				ivec2 pos;
				std::vector<std::string> dialogue;
				std::vector<ShopItem> stock;
				size_t dialogueIndex = 0;
				std::string statusMessage;
				bool open = false;
};


struct EntityPROP{
		std::string name;
		Texture texture;
		uint8_t maxHealth;
		uint8_t damage;
		uint8_t speed; //I WANT ENTITIES TO MOVE AT DIFFERENT PACES IN THE FUTURE. FOR NOW, 0 FOR STATIC ENTITIES, 1 FOR MOVING ENTITIES.

		std::vector<InventoryItem*> possibleDrops = {};
		InventoryItem* dedicatedDrop = nullptr;
};

extern std::vector<EntityPROP> entityDict;

#endif
