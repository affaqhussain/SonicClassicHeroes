#ifndef EGGSTINGER_H
#define EGGSTINGER_H
#include "Enemy.h"

// Final boss. Cruises above the player; every 10 seconds dives and destroys the floor.
class EggStinger : public Enemy
{
public:
    enum Phase { CRUISE, AIM, DIVE, STUCK, RISE };

private:
    Phase phase;
    int timer;

    static float cruiseY() { return 180.f; }
    void drillGround(World& world);
    bool enraged() const { return hp <= maxHp / 2; }

protected:
    void behave(World& world);

public:
    EggStinger(int identifier, int col, int health);

    bool isBoss() const { return true; }
    bool takeHit(int damage, World& world);
    HitBox spikeBox() const;
    int scoreValue() const { return 5000; }
    void draw(Canvas& canvas, World& world) const;
};

#endif
