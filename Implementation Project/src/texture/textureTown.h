#ifndef TEXTURETOWN_H
#define TEXTURETOWN_H

#include "texture.h"
#include <vector>
#include "tile/tile.h"
#include "item/item.h"
#include "font/font.h"
#include "entity/entity.h"
#include "tile/container.h"

bool initTextures(SDL_Renderer* renderer);
void destroyTextures();

#endif
