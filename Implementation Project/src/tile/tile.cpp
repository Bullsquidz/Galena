#include "tile/tile.h"
std::vector<Tile> tileDict = {
		{"Water",	{Texture("water1.png"),
									Texture("water2.png"),
									Texture("water3.png"),
									Texture("water4.png"),
									Texture("water5.png")}, IMPASSABLE, ANIMATED, .25},
		{"Grass",	{Texture("grass1.png"), 
									Texture("grass2.png"), 
									Texture("grass3.png")}, PASSABLE, INANIMATED},
		{"Plank", {Texture("plank.png")}, PASSABLE, INANIMATED},

		{"Player",	{Texture("player.png")}, IMPASSABLE, INANIMATED},
}; 

