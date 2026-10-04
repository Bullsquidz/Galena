#ifndef CONTAINER_H
#define CONTAINER_H

#include "tile/tile.h"
#include "item/item.h"
#include "essentials/HELL.h"
#include "texture/texture.h"
#include <vector>
#include <string>

//One line of a container type's contents.
//`id` indexes into itemDict, `amount` is how many to give.
struct ContainerEntry{
		uint8_t id;
		uint8_t amount = 1;
};

//The definition of a *kind* of container (chest, barrel, corpse, ...).
//Shared by every instance of that kind, like Tile in tileDict.
struct ContainerType{
		std::string name;
		std::vector<Texture> textures;     //1 or more, for animation
		bool animated = false;
		float frameTime = 0;
		std::vector<ContainerEntry> contents;
};

extern std::vector<ContainerType> containerDict;

//Handy IDs, can be used to add more types of containers
#define CHEST_SMALL 0
#define CHEST_LARGE 1


//A single container placed in the world.
//References a ContainerType by index; holds its own tile position.
class Container{
		public:
				Container() = default;
				Container(uint8_t type, ivec2 tilePos);

				//Move contents into `out`. No-op if already looted.
				//Caller decides *when* this fires (walk-over, keypress, menu).
				void loot(std::vector<InventoryItem>* out);

				//Draw at a screen position. Skips itself once looted.
				void draw(SDL_Renderer* renderer, fvec2 pixelPos, ivec2 size,
									int frame) const;

				uint8_t getType()   const { return type; }
				ivec2   getTilePos() const { return tilePos; }
				bool    isLooted()  const { return looted; }

		private:
				uint8_t type = 0;
				ivec2   tilePos{0, 0};
				bool    looted = false;
};

#endif