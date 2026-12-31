#ifndef TAILS_H
#define TAILS_H
#include "Character.h"

// Can fly the whole team for 7 seconds. Boost: +4 seconds of flight.
class Tails : public Character
{
protected:
    int frameCount(CharacterRow row) const;
    void onBoostStart();
    void onBoostEnd();

public:
    Tails() { giveFlight(); }
    const char* name() const { return "TAILS"; }
    TextureId texture() const { return TEX_TAILS; }
    float topSpeed() const { return 8.5f; }
    std::string boostMessage() const { return "TAILS +4 SECONDS FLIGHT!"; }
};

#endif
