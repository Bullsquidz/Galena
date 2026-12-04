#ifndef TILE_H
#define TILE_H

#include "texture/texture.h"
#include <vector>
#include <string>

#define UNPASSABLE 0
#define PASSABLE 1

#define INANIMATED 0
#define ANIMATED 1


#define WATER	0
#define GRASS 	1
#define PLANK	2
#define PLAYER	3
#define STONE	4
#define STAIRWAY 5



struct Tile{
	std::string name;
	std::vector<Texture> textures;
	bool passable;
	bool animated;
	double frameTime = 0;
};

inline std::vector<Tile> tileDict = { 
	{"Water",	{Texture("water1.png"),
				Texture("water2.png"),
				Texture("water3.png"),
				Texture("water4.png")}, UNPASSABLE, ANIMATED, .25},

	{"Grass",	{
				Texture("grass0.png"),
				Texture("grass0.png"),
				Texture("grass0.png"),
				Texture("grass1.png"),
				Texture("grass2.png"),
				Texture("grass5.png"),
				Texture("grass6.png"),
				Texture("grass3.png"),
				Texture("grass4.png"),}, PASSABLE, INANIMATED},

	{"Plank", {Texture("plank.png")}, PASSABLE, INANIMATED},

	{"Player",	{Texture("player.png")}, UNPASSABLE, INANIMATED},
	
	{"Stone",	{Texture("stonefloor1.png")}, PASSABLE, INANIMATED},
	{"Stairway",	{Texture("stairway1.png")}, PASSABLE, INANIMATED},
	{"Wall", {Texture("stonewall.png")}, UNPASSABLE, INANIMATED},
	{"Void", {Texture("void.png")}, UNPASSABLE, INANIMATED}

	

}; 
#endif
