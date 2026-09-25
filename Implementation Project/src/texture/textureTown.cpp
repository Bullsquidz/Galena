#include "textureTown.h"

/*std::map<std::string, Texture> textures{
		{ "Grass", 	Texture("grass.png")	},
		{ "Water", 	Texture("water.png")	}
};*/

Tile tileDict[]{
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


bool initTextures(SDL_Renderer* renderer){
		for(int i = 0; i < std::size(tileDict); i++){
				Tile* tile = &tileDict[i];
				for (int j = 0; j < tile->textures.size(); j++){
						if (!tile->textures[j].loadFromFile(renderer)){
								SDL_Log("Texture (%s) failed to load!\n", tile->name.c_str());
								return false;
						}
						SDL_Log("Texture {%s} loaded.\n", tile->name.c_str());
				}
		}
		return true;
}

void destroyTextures(){
		for(int i = 0; i < std::size(tileDict); i++){
				for (int j = 0; j < tileDict[i].textures.size(); j++){
						tileDict[i].textures[j].destroyTexture();	
				}
		}
		/*for (auto& entry : textures){
				entry.second.destroyTexture();
		}*/
}
