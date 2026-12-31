#ifndef SONIC_H
#define SONIC_H
#include "Character.h"

// Fastest character. Boost: +4 speed.
class Sonic : public Character
{
protected:
    int frameCount(CharacterRow row) const;

public:
    const char* name() const { return "SONIC"; }
    TextureId texture() const { return TEX_SONIC; }
    float topSpeed() const { return hasBoost() ? 15.f : 11.f; }
    std::string boostMessage() const { return "SONIC SPEED BOOST!"; }
};

#endif
