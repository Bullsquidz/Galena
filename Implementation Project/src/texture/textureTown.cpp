#include "textureTown.h"

bool textureInitialize(std::string name, Texture* texture, SDL_Renderer* renderer){
	if (!texture->loadFromFile(renderer)){
		SDL_Log("Texture (%s) failed to load!\n", name.c_str());
		return false;
	}
	SDL_Log("Texture {%s} loaded.\n", name.c_str());
	return true;
}

bool initTextures(SDL_Renderer* renderer){
	for(int i = 0; i < tileDict.size(); i++){
		Tile* tile = &tileDict[i];
		for (int j = 0; j < tile->textures.size(); j++){
			if (!textureInitialize(tile->name, &tile->textures[j], renderer)) 
				return false;
		}
	}

	for (int i = 0; i < itemDict.size(); i++){
		ItemENTRY* item = &itemDict.at(i);
		if (!textureInitialize(item->name, &item->texture, renderer)) 
			return false;
	}


	for (auto& element : alphabet){
		if (!textureInitialize(&element.first, &element.second, renderer)) 
			return false;
	}

	for (int i = 0; i < entityDict.size(); i++){
		EntityENTRY* entity = &entityDict.at(i);
		if (!textureInitialize(entity->name, &entity->texture, renderer)) 
			return false;
	}

	for (int i = 0; i < containerDict.size(); i++){
		ContainerType* chest = &containerDict.at(i);
		for (int j = 0; j < chest->textures.size(); j++){

				if (!textureInitialize(chest->name, &chest->textures[j], renderer)) 
						return false;
		}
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

	for (int i = 0; i < containerDict.size(); i++){
		for (int j = 0; j < containerDict[i].textures.size(); j++){
				containerDict[i]. textures[j].destroyTexture();
		}
	}

}
