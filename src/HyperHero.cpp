#include "HyperHero.h"

HyperHero::HyperHero()
{
    box.w = 52;
    box.h = 104;
    giveFlight();
    givePunch();
}

int HyperHero::frameCount(CharacterRow row) const
{
    // uses the Sonic atlas at a larger size
    static const int frames[] = { 1, 12, 8, 8, 10, 4, 8, 1, 10 };
    return frames[row];
}
