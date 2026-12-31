#include "SpecialBoost.h"
#include "World.h"

SpecialBoost::SpecialBoost(int identifier, int col, int row)
    : Collectible(identifier, col * Config::TILE + 4.f, row * Config::TILE + 4.f, 56, 60) {}

void SpecialBoost::onCollect(World& world)
{
    alive = false;
    Character& hero = world.team().leader();
    hero.applyBoost();                        // polymorphic: depends on the character
    world.audio().play(SND_BOOST);
    world.showMessage(hero.boostMessage(), 150);
}

void SpecialBoost::draw(Canvas& canvas, World& world) const
{
    canvas.draw(world.assets().texture(TEX_ITEMS), sf::IntRect(3 * 64 + 16, 3 * 64 + 32, 32, 32),
                box.x - 4 - world.cameraX(), box.y - 4, 2.f, 2.f);
}
