#include "Projectile.h"
#include "World.h"

Projectile::Projectile(float centerX, float centerY, float speedX, float speedY, float fall, int look)
    : Entity(centerX - 10, centerY - 10, 20, 20), gravity(fall), life(4 * Config::FPS), kind(look)
{
    vx = speedX;
    vy = speedY;
}

void Projectile::update(World& world)
{
    vy += gravity;
    box.x += vx;
    box.y += vy;
    int col = static_cast<int>(box.centerX()) / Config::TILE;
    int row = static_cast<int>(box.centerY()) / Config::TILE;
    if (--life <= 0 || box.y > Config::SCREEN_H || world.map().isSolid(col, row)) alive = false;
}

void Projectile::draw(Canvas& canvas, World& world) const
{
    canvas.draw(world.assets().texture(TEX_ITEMS), sf::IntRect(kind * 64, 4 * 64, 64, 64),
                box.centerX() - world.cameraX() - 64, box.centerY() - 64, 2.f, 2.f);
}
