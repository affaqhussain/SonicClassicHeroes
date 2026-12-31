#ifndef FLYINGENEMY_H
#define FLYINGENEMY_H
#include "Enemy.h"

// Base of the flying badniks: ignores gravity and terrain.
class FlyingEnemy : public Enemy
{
protected:
    void flyTowards(float targetX, float targetY, float speed);

public:
    FlyingEnemy(int identifier, float x, float y, float w, float h, int health)
        : Enemy(identifier, x, y, w, h, health) {}
};

#endif
