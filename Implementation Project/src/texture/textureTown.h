#ifndef TEXTURETOWN_H
#define TEXTURETOWN_H

//#include <map>
#include <string>
#include "texture.h"
#include <vector>

#define IMPASSABLE 0
#define PASSABLE 1

#define INANIMATED 0
#define ANIMATED 1

//extern std::map<std::string, Texture> textures;

struct Tile{
		std::string name;
		std::vector<Texture> textures;
		bool passable;
		bool animated;
		float frameTime = 0;
};

extern Tile tileDict[]; 


bool initTextures(SDL_Renderer* renderer);
void destroyTextures();

#endif
