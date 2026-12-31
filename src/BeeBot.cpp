#include "BeeBot.h"
#include "World.h"
#include "Projectile.h"
#include <cmath>

BeeBot::BeeBot(int identifier, int col, int row, int health)
    : FlyingEnemy(identifier, col * 64.f + 4, row * 64.f + 8, 56, 40, health), clock(0), shootTimer(120)
{
    anim.play(4, 4, 5);
}

void BeeBot::behave(World& world)
{
    clock++;
    // horizontal sweep
    box.x += facing * 2.2f;
    if (box.x > homeX + 240) facing = -1;
    if (box.x < homeX - 240) facing = 1;
    // zig-zag (triangle wave)
    int t = clock % 80;
    box.y = homeY + (t < 40 ? t : 80 - t) * 2.2f - 44;

    const HitBox& prey = world.team().leader().hitbox();
    float dx = prey.centerX() - box.centerX();
    float dy = prey.centerY() - box.centerY();
    if (--shootTimer <= 0 && std::fabs(dx) < 600)
    {
        float length = std::sqrt(dx * dx + dy * dy) + 0.01f;
        world.addProjectile(new Projectile(box.centerX(), box.bottom(), dx / length * 5, dy / length * 5, 0.f, 0));
        world.audio().play(SND_SHOT);
        shootTimer = 5 * Config::FPS;
    }
}
