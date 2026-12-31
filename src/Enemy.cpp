#include "Enemy.h"
#include "World.h"
#include <cmath>

Enemy::Enemy(int identifier, float x, float y, float w, float h, int health)
    : Entity(x, y, w, h), id(identifier), hp(health), maxHp(health), invulnerable(0),
      homeX(x), homeY(y), facing(-1), artFacing(-1) {}

void Enemy::update(World& world)
{
    // enemies far away from the camera sleep
    if (!isBoss() && std::fabs(box.centerX() - (world.cameraX() + Config::SCREEN_W / 2)) > Config::SCREEN_W) return;
    if (invulnerable > 0) invulnerable--;
    behave(world);
    anim.update();
    if (box.y > Config::SCREEN_H) alive = false;
}

bool Enemy::takeHit(int damage, World& world)
{
    if (invulnerable > 0 || !alive) return false;
    hp -= damage;
    invulnerable = 36;
    if (hp > 0)
    {
        world.audio().play(SND_BOSSHIT);
        return false;
    }
    alive = false;
    world.enemyDestroyed(*this);
    return true;
}

void Enemy::draw(Canvas& canvas, World& world) const
{
    if (invulnerable > 0 && (invulnerable / 4) % 2 == 0) return;
    canvas.draw(world.assets().texture(TEX_ENEMIES), anim.frame(),
                box.centerX() - world.cameraX() - 64, box.bottom() - 120, 2.f, 2.f, facing != artFacing);
}
