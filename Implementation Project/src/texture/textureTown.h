#ifndef TEXTURETOWN_H
#define TEXTURETOWN_H

#include <map>
#include <string>
#include "texture.h"

#define IMPASSABLE 0
#define PASSABLE 1


//extern std::map<std::string, Texture> textures;

struct Tile{
		std::string name;
		Texture texture;
		bool passable;
};

extern Tile tileDict[]; 


bool initTextures(SDL_Renderer* renderer);
void destroyTextures();

#endif
