#include "Ring.h"
#include "World.h"

Ring::Ring(int identifier, int col, int row)
    : Collectible(identifier, col * Config::TILE + 16.f, row * Config::TILE + 16.f, 32, 32)
{
    anim.play(0, 4, 8);
}

void Ring::onCollect(World& world)
{
    alive = false;
    world.ringCollected(*this);
}

void Ring::draw(Canvas& canvas, World& world) const
{
    canvas.draw(world.assets().texture(TEX_ITEMS), anim.frame(),
                box.centerX() - world.cameraX() - 64, box.centerY() - 64, 2.f, 2.f);
}
