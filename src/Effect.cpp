#include "Effect.h"
#include "World.h"

Effect::Effect(Kind type, float x, float y, float speedX, float speedY, int debrisColour)
    : Entity(x, y, 0, 0), kind(type), life(24), column(2 + debrisColour)
{
    vx = speedX;
    vy = speedY;
    if (kind == SPARKLE) anim.play(1, 4, 5, false);
    else if (kind == EXPLOSION) { anim.play(2, 5, 5, false); life = 25; }
    else life = 40;
}

void Effect::update()
{
    anim.update();
    if (kind == DEBRIS) vy += 0.7f;
    box.x += vx;
    box.y += vy;
    if (--life <= 0) alive = false;
}

void Effect::draw(Canvas& canvas, World& world) const
{
    sf::IntRect area = kind == DEBRIS ? sf::IntRect(column * 64, 4 * 64, 64, 64) : anim.frame();
    float scale = kind == EXPLOSION ? 2.5f : 2.f;
    canvas.draw(world.assets().texture(TEX_ITEMS), area,
                box.x - world.cameraX() - 32 * scale, box.y - 32 * scale, scale, scale);
}
