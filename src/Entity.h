#ifndef ENTITY_H
#define ENTITY_H
#include "HitBox.h"

class Canvas;
class World;

// Abstract base of everything that lives in the world.
class Entity
{
protected:
    HitBox box;
    float vx, vy;
    bool alive;

public:
    Entity(float x, float y, float w, float h) : box(x, y, w, h), vx(0), vy(0), alive(true) {}
    virtual ~Entity() {}

    virtual void draw(Canvas& canvas, World& world) const = 0;

    const HitBox& hitbox() const { return box; }
    bool isAlive() const { return alive; }
    void kill() { alive = false; }
    float velocityX() const { return vx; }
    float velocityY() const { return vy; }
    void setVelocity(float newVx, float newVy) { vx = newVx; vy = newVy; }
    void setPosition(float x, float y) { box.x = x; box.y = y; }
};

#endif
