#ifndef FLIGHTABILITY_H
#define FLIGHTABILITY_H
#include "Ability.h"

// Press jump again in mid-air to fly for up to 7 seconds. Recharges on landing.
class FlightAbility : public Ability
{
private:
    int remaining;
    int capacity;
    bool flying;
    int soundTimer;

public:
    FlightAbility();
    void update(Character& owner, const Controls& controls, World& world);
    void reset();
    void addBonus(int frames);
    void removeBonus();
    bool isFlying() const { return flying; }
    int framesLeft() const { return remaining; }
    int maxFrames() const { return capacity; }
};

#endif
