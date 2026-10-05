#include "textureTown.h"

bool initTextures(SDL_Renderer* renderer){
		for(int i = 0; i < tileDict.size(); i++){
				Tile* tile = &tileDict[i];
				for (int j = 0; j < tile->textures.size(); j++){
						if (!tile->textures[j].loadFromFile(renderer)){
								SDL_Log("Texture (%s) failed to load!\n", tile->name.c_str());
								return false;
						}
						SDL_Log("Texture {%s} loaded.\n", tile->name.c_str());
				}
		}

		for (int i = 0; i < itemDict.size(); i++){
				Item* item = &itemDict.at(i);
				
				if (!item->texture.loadFromFile(renderer)){
						SDL_Log("Texture (%s) failed to load!\n", item->name.c_str());
						return false;
				}
				SDL_Log("Texture {%s} loaded.\n", item->name.c_str());
		}


		for (auto& element : alphabet){
				if (!element.second.loadFromFile(renderer)){
						SDL_Log("Texture (%c) failed to load!\n", element.first);
						return false;
				}
				SDL_Log("Texture {%c} loaded.\n", element.first);
		}


		return true;
}

void destroyTextures(){
		for(int i = 0; i < tileDict.size(); i++){
				for (int j = 0; j < tileDict[i].textures.size(); j++){
						tileDict[i].textures[j].destroyTexture();	
				}
		}

		for (int i = 0; i < itemDict.size(); i++){
				itemDict.at(i).texture.destroyTexture();
		}

		for (auto& element : alphabet){
				element.second.destroyTexture();
		}
}
