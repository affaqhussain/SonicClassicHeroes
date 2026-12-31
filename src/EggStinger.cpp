#include "EggStinger.h"
#include "World.h"
#include <cmath>

EggStinger::EggStinger(int identifier, int col, int health)
    : Enemy(identifier, col * 64.f, cruiseY(), 112, 102, health), phase(CRUISE), timer(10 * Config::FPS)
{
    anim = Animation(80);
    anim.play(0, 4, 5);
}

HitBox EggStinger::spikeBox() const
{
    return HitBox(box.centerX() - 14, box.bottom() - 4, 28, 46);
}

void EggStinger::behave(World& world)
{
    const HitBox& prey = world.team().leader().hitbox();
    const float floorY = 11.f * Config::TILE;
    float speed = enraged() ? 5.f : 3.2f;

    switch (phase)
    {
    case CRUISE:
        anim.play(invulnerable > 0 ? 2 : 0, 4, 5);
        box.x += facing * speed;
        if (box.x < 70) facing = 1;
        if (box.right() > world.map().pixelWidth() - 70) facing = -1;
        if (std::fabs(box.y - cruiseY()) > 4) box.y += box.y < cruiseY() ? 4.f : -4.f;
        if (--timer <= 0) { phase = AIM; timer = 50; }
        break;

    case AIM:     // hover over the player as a warning
        anim.play(1, 4, 3);
        if (std::fabs(prey.centerX() - box.centerX()) > 6)
            box.x += prey.centerX() > box.centerX() ? 6.f : -6.f;
        if (--timer <= 0) phase = DIVE;
        break;

    case DIVE:
        anim.play(1, 4, 2);
        box.y += enraged() ? 12.f : 9.f;
        if (box.bottom() >= floorY)
        {
            box.y = floorY - box.h;
            drillGround(world);
            phase = STUCK;
            timer = enraged() ? 120 : 170;
        }
        break;

    case STUCK:   // the window to attack
        anim.play(invulnerable > 0 ? 2 : 0, 4, 8);
        if (--timer <= 0) phase = RISE;
        break;

    case RISE:
        anim.play(invulnerable > 0 ? 2 : 0, 4, 5);
        box.y -= 5.f;
        if (box.y <= cruiseY()) { phase = CRUISE; timer = 10 * Config::FPS; }
        break;
    }
}

void EggStinger::drillGround(World& world)
{
    int col = static_cast<int>(box.centerX()) / Config::TILE;
    int remaining = 0;
    for (int c = 0; c < world.map().width(); c++)
        if (world.map().isSolid(c, 11)) remaining++;
    // always leave enough floor to finish the fight
    if (remaining > 9 && world.map().isSolid(col, 11) && col > 0 && col < world.map().width() - 1)
        world.breakTile(col, 11);
    world.audio().play(SND_EXPLOSION);
}

bool EggStinger::takeHit(int damage, World& world)
{
    if (invulnerable > 0) return false;
    bool dead = Enemy::takeHit(damage, world);
    if (!dead) invulnerable = 45;
    return dead;
}

void EggStinger::draw(Canvas& canvas, World& world) const
{
    canvas.draw(world.assets().texture(TEX_BOSS), anim.frame(),
                box.centerX() - world.cameraX() - 80, box.y - 12, 2.f, 2.f);
}
