#ifndef HYPERHERO_H
#define HYPERHERO_H
#include "Character.h"

// Cheat-code form ("OOPS"): bigger, invincible, Sonic speed + Tails flight + Knuckles punch.
class HyperHero : public Character
{
protected:
    int frameCount(CharacterRow row) const;

public:
    HyperHero();
    const char* name() const { return "HYPER HERO"; }
    TextureId texture() const { return TEX_SONIC; }
    float topSpeed() const { return 15.f; }
    std::string boostMessage() const { return "ALREADY AT MAXIMUM POWER!"; }
    float drawScale() const { return 3.f; }
    int ballDamage() const { return 3; }
    bool isInvincible() const { return true; }
};

#endif
