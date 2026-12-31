#include "CrabMeat.h"
#include "World.h"
#include "Projectile.h"
#include <cmath>

CrabMeat::CrabMeat(int identifier, int col, int row, int health)
    : CrawlingEnemy(identifier, col * 64.f, row * 64.f + 8, 68, 56, health), shootTimer(150), heading(-1)
{
    anim.play(1, 7, 8);
}

void CrabMeat::behave(World& world)
{
    fall(world);
    shootTimer--;
    if (shootTimer > 40)
    {
        anim.play(1, 7, 8);
        if (box.x > homeX + 3 * Config::TILE) heading = -1;
        if (box.x < homeX - 3 * Config::TILE) heading = 1;
        if (!walk(world, heading, 1.5f)) heading = -heading;
    }
    else anim.play(1, 10, 4);   // claws up while aiming

    if (shootTimer <= 0)
    {
        if (std::fabs(world.team().leader().hitbox().centerX() - box.centerX()) < 700)
        {
            world.addProjectile(new Projectile(box.x, box.y + 10, -3.5f, -8.f, 0.35f, 1));
            world.addProjectile(new Projectile(box.right(), box.y + 10, 3.5f, -8.f, 0.35f, 1));
            world.audio().play(SND_SHOT);
        }
        shootTimer = 4 * Config::FPS;
    }
}
