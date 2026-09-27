#ifndef FONT_H
#define FONT_H

#include <map>
#include "essentials/HELL.h"
#include "texture/texture.h"


extern std::map<char, Texture> alphabet;

void printText(SDL_Renderer* renderer, std::string message, fvec2 pos = {0,0}, uint8_t size = 16);

#endif
