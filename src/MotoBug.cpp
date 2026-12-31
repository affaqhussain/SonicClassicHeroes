#include "MotoBug.h"
#include "World.h"
#include <cmath>

MotoBug::MotoBug(int identifier, int col, int row, int health)
    : CrawlingEnemy(identifier, col * 64.f, row * 64.f + 12, 60, 52, health)
{
    anim.play(0, 5, 7);
}

void MotoBug::behave(World& world)
{
    fall(world);
    float prey = world.team().leader().hitbox().centerX();
    float section = 7.f * Config::TILE;
    if (std::fabs(prey - homeX) > section) return;   // player is outside the section
    float dx = prey - box.centerX();
    if (std::fabs(dx) > 6) walk(world, dx > 0 ? 1 : -1, 2.4f);
}
