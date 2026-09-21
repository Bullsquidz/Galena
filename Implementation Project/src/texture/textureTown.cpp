#include "textureTown.h"

/*std::map<std::string, Texture> textures{
		{ "Grass", 	Texture("grass.png")	},
		{ "Water", 	Texture("water.png")	}
};*/

Tile tileDict[]{
		{"Grass",	Texture("grass.png"), PASSABLE},
		{"Water",	Texture("water.png"), IMPASSABLE},
		{"Player",	Texture("player.png"), IMPASSABLE},
};


bool initTextures(SDL_Renderer* renderer){
		for(int i = 0; i < std::size(tileDict); i++){
				Tile* tile = &tileDict[i];
				if (!tile->texture.loadFromFile(renderer)){
						SDL_Log("Texture (%s) failed to load!\n", tile->name.c_str());
						return false;
				}
				SDL_Log("Texture {%s} loaded.\n", tile->name.c_str());
		}
		return true;

		/*for( auto& entry : textures){
				if(!entry.second.loadFromFile(renderer)){
						SDL_Log("Texture (%s) failed to load!\n", entry.first.c_str());
						return false;
				}
				SDL_Log("Texture {%s} loaded.\n", entry.first.c_str());
		}
		return true;*/
}

void destroyTextures(){
		for(int i = 0; i < sizeof(tileDict)-1; i++){
			tileDict[i].texture.destroyTexture();	
		}
		/*for (auto& entry : textures){
				entry.second.destroyTexture();
		}*/
}
