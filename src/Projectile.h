#ifndef PROJECTILE_H
#define PROJECTILE_H
#include "Entity.h"

// Shot fired by Bee-Bot and CrabMeat.
class Projectile : public Entity
{
private:
    float gravity;
    int life;
    int kind;

public:
    Projectile(float centerX, float centerY, float speedX, float speedY, float fall, int look);
    void update(World& world);
    void draw(Canvas& canvas, World& world) const;
};

#endif
