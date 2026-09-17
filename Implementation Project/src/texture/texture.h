#ifndef TEXTURE_H
#define TEXTURE_H

#include <SDL3_image/SDL_image.h>
#include "essentials/HELL.h"
#include <string>

class Texture{
		public:
				Texture(std::string p);
				~Texture();
		
				void destroyTexture();
				bool loadFromFile(SDL_Renderer* renderer);
				void render(SDL_Renderer* renderer, fvec2 pos, ivec2 newSize = ivec2(-1,-1));

		private:
				SDL_Texture* texture;
				std::string path;
				ivec2 size;
};

#endif
