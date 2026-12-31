#include "BatBrain.h"
#include "World.h"
#include <cmath>

BatBrain::BatBrain(int identifier, int col, int row, int health)
    : FlyingEnemy(identifier, col * 64.f + 10, row * 64.f, 44, 52, health), awake(false)
{
    artFacing = 1;
    anim.play(3, 1, 8);
}

void BatBrain::behave(World& world)
{
    const HitBox& prey = world.team().leader().hitbox();
    if (!awake && std::fabs(prey.centerX() - box.centerX()) < 380) awake = true;
    if (!awake) return;
    anim.play(2, 4, 6);
    flyTowards(prey.centerX(), prey.centerY(), 1.7f);
}
