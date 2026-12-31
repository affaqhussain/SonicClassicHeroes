#include "Tails.h"
#include "FlightAbility.h"

int Tails::frameCount(CharacterRow row) const
{
    static const int frames[] = { 8, 12, 8, 6, 8, 4, 4, 1, 10 };
    return frames[row];
}

void Tails::onBoostStart() { flight->addBonus(Config::FLIGHT_BONUS_FRAMES); }

void Tails::onBoostEnd() { flight->removeBonus(); }
