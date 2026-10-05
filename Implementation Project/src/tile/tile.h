#ifndef TILE_H
#define TILE_H

#include "texture/texture.h"
#include <vector>
#include <string>

#define IMPASSABLE 0
#define PASSABLE 1

#define INANIMATED 0
#define ANIMATED 1


#define WATER		0
#define GRASS 	1
#define PLANK		2
#define PLAYER	3



struct Tile{
		std::string name;
		std::vector<Texture> textures;
		bool passable;
		bool animated;
		float frameTime = 0;
};

extern std::vector<Tile> tileDict; 

#endif
