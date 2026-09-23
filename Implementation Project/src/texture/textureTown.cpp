#include "textureTown.h"

/*std::map<std::string, Texture> textures{
		{ "Grass", 	Texture("grass.png")	},
		{ "Water", 	Texture("water.png")	}
};*/

Tile tileDict[]{
		{"Grass",	{Texture("grass1.png"), 
									Texture("grass2.png"), 
									Texture("grass3.png")}, PASSABLE},
		{"Water",	{Texture("water.png")}, IMPASSABLE},
		{"Player",	{Texture("player.png")}, IMPASSABLE},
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
