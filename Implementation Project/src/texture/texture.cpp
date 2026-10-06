#include "texture/texture.h"

Texture::Texture(std::string p){
		texture = nullptr;
		path = "txtrs/" + p; 
		size = {0,0};
}

Texture::~Texture(){
		destroyTexture();
}

void Texture::destroyTexture(){
		SDL_DestroyTexture(texture);
		texture = nullptr;
		size = {0,0};
}

bool Texture::loadFromFile(SDL_Renderer* renderer){
		destroyTexture();

		SDL_Surface* loadSurface = IMG_Load(path.c_str());
		if (loadSurface == nullptr)
				SDL_Log("Unable to load image %s! Error: %s\n", path.c_str(), SDL_GetError());
		else{

				texture = SDL_CreateTextureFromSurface(renderer, loadSurface);
				
				SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
				
				if (texture	 == nullptr)
						SDL_Log("Cannot create texture from loadSurface! Error: %s\n", SDL_GetError());
				else{
						size = {loadSurface->w, loadSurface->h};
				}
				
				SDL_DestroySurface(loadSurface);
		}
		return texture != nullptr; 
}

void Texture::render(SDL_Renderer* renderer, fvec2 pos, ivec2 newSize){
		SDL_FRect rect;
		if (newSize.x == -1 && newSize.y == -1)
				rect = {pos.x, pos.y, static_cast<float>(cellSize), static_cast<float>(cellSize)};
		else
				rect = {pos.x, pos.y, static_cast<float>(newSize.x), static_cast<float>(newSize.y)};
		
		SDL_RenderTexture(renderer, texture, nullptr, &rect);
}
