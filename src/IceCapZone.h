#ifndef ICECAPZONE_H
#define ICECAPZONE_H
#include "Level.h"

// Level 2 (medium): slippery ice, quicker acceleration and braking.
class IceCapZone : public Level
{
public:
    IceCapZone();
    std::string name() const { return "ICE CAP ZONE"; }
    std::string file() const { return "level2.txt"; }
    int theme() const { return 1; }
    TextureId background() const { return TEX_BG_ICE; }
    std::string music() const { return "ice.wav"; }
    int timeLimitSeconds() const { return 360; }
    PhysicsProfile physics() const;
};

#endif
