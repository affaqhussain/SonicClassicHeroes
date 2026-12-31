#ifndef DEATHEGGZONE_H
#define DEATHEGGZONE_H
#include "Level.h"

// Level 3 (hard): space station with low gravity and slower movement.
class DeathEggZone : public Level
{
public:
    DeathEggZone();
    std::string name() const { return "DEATH EGG ZONE"; }
    std::string file() const { return "level3.txt"; }
    int theme() const { return 2; }
    TextureId background() const { return TEX_BG_SPACE; }
    std::string music() const { return "space.wav"; }
    int timeLimitSeconds() const { return 420; }
    PhysicsProfile physics() const;
};

#endif
