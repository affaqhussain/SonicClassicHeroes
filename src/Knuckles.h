#ifndef KNUCKLES_H
#define KNUCKLES_H
#include "Character.h"

// Punches through breakable walls. Boost: 15 seconds of invincibility.
class Knuckles : public Character
{
protected:
    int frameCount(CharacterRow row) const;

public:
    Knuckles() { givePunch(); }
    const char* name() const { return "KNUCKLES"; }
    TextureId texture() const { return TEX_KNUCKLES; }
    float topSpeed() const { return 7.5f; }
    std::string boostMessage() const { return "KNUCKLES IS INVINCIBLE!"; }
    bool boostGivesInvincibility() const { return true; }
};

#endif
