#include "ExtraLife.h"
#include "World.h"

ExtraLife::ExtraLife(int identifier, int col, int row)
    : Collectible(identifier, col * Config::TILE + 4.f, row * Config::TILE + 4.f, 56, 60) {}

void ExtraLife::onCollect(World& world)
{
    alive = false;
    world.team().addHealth();
    world.audio().play(SND_LIFE);
    world.showMessage("EXTRA LIFE!", 120);
}

void ExtraLife::draw(Canvas& canvas, World& world) const
{
    canvas.draw(world.assets().texture(TEX_ITEMS), sf::IntRect(2 * 64 + 16, 3 * 64 + 32, 32, 32),
                box.x - 4 - world.cameraX(), box.y - 4, 2.f, 2.f);
}
