#include "FollowerAI.h"
#include "Character.h"
#include "World.h"
#include <cmath>

Controls FollowerAI::think(const Character& me, const Character& leader, World& world, int slot)
{
    Controls c;
    const HitBox& mine = me.hitbox();
    const HitBox& target = leader.hitbox();
    float goal = target.centerX() - leader.facingDirection() * 62.f * slot;
    float dx = goal - mine.centerX();

    if (dx > 24) c.right = true;
    else if (dx < -24) c.left = true;

    int dir = c.right ? 1 : (c.left ? -1 : 0);
    const int T = Config::TILE;
    const TileMap& map = world.map();

    bool wallAhead = false, pitAhead = false;
    if (dir != 0)
    {
        int col = static_cast<int>(mine.centerX() + dir * 46) / T;
        int feet = static_cast<int>(mine.bottom() - 4) / T;
        wallAhead = map.isSolid(col, feet) || map.get(col, feet) == 'k';
        pitAhead = true;
        for (int r = feet + 1; r <= feet + 3; r++)
            if (map.isSupport(col, r)) pitAhead = false;
    }
    bool leaderAbove = target.bottom() < mine.bottom() - 90 && std::fabs(dx) < 220;

    if (me.isOnGround() && (wallAhead || pitAhead || leaderAbove) && !wasJumping)
    {
        c.jumpPressed = true;
        c.jumpHeld = true;
    }
    else if (!me.isOnGround() && me.velocityY() < 0) c.jumpHeld = true;
    else if (!me.isOnGround() && me.flightAbility() && me.velocityY() > 3 && mine.bottom() > target.bottom() + 40)
    {
        c.jumpPressed = true;     // Tails flies to catch up
        c.jumpHeld = true;
    }
    wasJumping = c.jumpPressed;

    stuckFrames = std::fabs(dx) > 260 ? stuckFrames + 1 : 0;
    return c;
}

bool FollowerAI::needsRespawn(const Character& me, const Character& leader) const
{
    const HitBox& mine = me.hitbox();
    const HitBox& target = leader.hitbox();
    return mine.y > Config::ROWS * Config::TILE                       // fell in a pit
           || std::fabs(mine.centerX() - target.centerX()) > 520      // left the screen
           || stuckFrames > 100;
}
