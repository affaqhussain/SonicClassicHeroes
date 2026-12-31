#include "CrawlingEnemy.h"
#include "World.h"

void CrawlingEnemy::fall(World& world)
{
    vy += world.physics().gravity;
    if (vy > 16) vy = 16;
    float still = 0;
    grounded = world.map().move(box, still, vy).onGround;
}

bool CrawlingEnemy::walk(World& world, int direction, float speed)
{
    facing = direction;
    if (!grounded) return true;
    const int T = Config::TILE;
    float front = direction > 0 ? box.right() + speed : box.x - speed;
    int col = static_cast<int>(front) / T;
    int feet = static_cast<int>(box.bottom() - 4) / T;
    if (world.map().isSolid(col, feet) || !world.map().isSupport(col, feet + 1)
        || world.map().get(col, feet + 1) == 'k')
        return false;
    box.x += direction * speed;
    return true;
}
