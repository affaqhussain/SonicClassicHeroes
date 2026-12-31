#ifndef COLLECTIBLE_H
#define COLLECTIBLE_H
#include "Entity.h"
#include "Animation.h"

// Abstract pick-up. Each sub-class decides what collecting it does.
class Collectible : public Entity
{
private:
    int id;

protected:
    Animation anim;

public:
    Collectible(int identifier, float x, float y, float w, float h)
        : Entity(x, y, w, h), id(identifier) {}

    int getId() const { return id; }
    void update() { anim.update(); }
    virtual void onCollect(World& world) = 0;
};

#endif
