#include "Knuckles.h"

int Knuckles::frameCount(CharacterRow row) const
{
    static const int frames[] = { 8, 12, 8, 8, 8, 4, 8, 6, 10 };
    return frames[row];
}
