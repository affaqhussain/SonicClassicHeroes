#ifndef PUNCHABILITY_H
#define PUNCHABILITY_H
#include "Ability.h"
#include "HitBox.h"

// X = punch: breaks breakable walls (Down + X breaks the floor) and hits enemies.
class PunchAbility : public Ability
{
private:
    int timer;

public:
    PunchAbility() : timer(0) {}
    void update(Character& owner, const Controls& controls, World& world);
    void reset() { timer = 0; }
    bool isPunching() const { return timer > 0; }
    HitBox fist(const Character& owner) const;
};

#endif
