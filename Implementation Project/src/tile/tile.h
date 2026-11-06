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
#define MELEEATTACK 4



struct Tile{
		std::string name;
		std::vector<Texture> textures;
		bool passable;
		bool animated;
		double frameTime = 0;
};

inline std::vector<Tile>tileDict = {
		{"Water",	{Texture("water1.png"),
									Texture("water2.png"),
									Texture("water3.png"),
									Texture("water4.png")}, IMPASSABLE, ANIMATED, .25},
		{"Grass",	{Texture("grass1.png")}, PASSABLE, INANIMATED},
		{"Plank", {Texture("plank.png")}, PASSABLE, INANIMATED},

		{"Player",	{Texture("player.png")}, IMPASSABLE, INANIMATED},
		{"MeleeAttack", {Texture("MeleeHit1.png"), 
			Texture("MeleeHit2.png"), 
			Texture("MeleeHit3.png"), 
			Texture("MeleeHit4.png"), 
			Texture("MeleeHit5.png"), 
			Texture("MeleeHit6.png")}, PASSABLE, ANIMATED, .1}
}; 
#endif
