#ifndef ENEMY_H
#define ENEMY_H

#include "entity/entity.h"
#include <vector>

class Enemy : public Entity {
public:
    void dealDamage(Entity* target);

    Item* dropLoot();
};

#endif
