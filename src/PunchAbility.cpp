#include "PunchAbility.h"
#include "Character.h"
#include "Controls.h"
#include "World.h"

HitBox PunchAbility::fist(const Character& owner) const
{
    const HitBox& b = owner.hitbox();
    float reach = 44.f;
    float x = owner.facingDirection() > 0 ? b.right() : b.x - reach;
    return HitBox(x, b.y + 4, reach, b.h - 8);
}

void PunchAbility::update(Character& owner, const Controls& controls, World& world)
{
    if (timer > 0) timer--;
    if (!controls.punchPressed || timer > 0) return;

    timer = 20;
    world.audio().play(SND_JUMP);

    HitBox area = fist(owner);
    if (controls.down) area = HitBox(owner.hitbox().x, owner.hitbox().bottom() + 2, owner.hitbox().w, 20);

    const int T = Config::TILE;
    for (int r = static_cast<int>(area.y) / T; r <= static_cast<int>(area.bottom() - 0.1f) / T; r++)
        for (int c = static_cast<int>(area.x) / T; c <= static_cast<int>(area.right() - 0.1f) / T; c++)
            if (world.map().get(c, r) == 'b') world.breakTile(c, r);
}
