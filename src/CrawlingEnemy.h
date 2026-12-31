#ifndef CRAWLINGENEMY_H
#define CRAWLINGENEMY_H
#include "Enemy.h"

// Base of the ground badniks: gravity, walls and no walking off ledges.
class CrawlingEnemy : public Enemy
{
private:
    bool grounded;

protected:
    // returns false when blocked by a wall, spikes or a ledge
    bool walk(World& world, int direction, float speed);
    void fall(World& world);

public:
    CrawlingEnemy(int identifier, float x, float y, float w, float h, int health)
        : Enemy(identifier, x, y, w, h, health), grounded(false) {}
};

#endif
