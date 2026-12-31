#ifndef EFFECT_H
#define EFFECT_H
#include "Entity.h"
#include "Animation.h"

// Short lived visual: explosion, ring sparkle or flying debris.
class Effect : public Entity
{
public:
    enum Kind { SPARKLE, EXPLOSION, DEBRIS };

private:
    Kind kind;
    Animation anim;
    int life;
    int column;

public:
    // x, y = centre of the effect
    Effect(Kind type, float x, float y, float speedX = 0, float speedY = 0, int debrisColour = 0);
    void update();
    void draw(Canvas& canvas, World& world) const;
};

#endif
