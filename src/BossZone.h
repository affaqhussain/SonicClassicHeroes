#ifndef BOSSZONE_H
#define BOSSZONE_H
#include "Level.h"

// Final arena against the Egg Stinger.
class BossZone : public Level
{
public:
    BossZone() {}
    std::string name() const { return "EGG STINGER"; }
    std::string file() const { return "boss.txt"; }
    int theme() const { return 3; }
    TextureId background() const { return TEX_BG_BOSS; }
    std::string music() const { return "boss.wav"; }
    int timeLimitSeconds() const { return 240; }
    PhysicsProfile physics() const;
    bool isBossLevel() const { return true; }
};

#endif
