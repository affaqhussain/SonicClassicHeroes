#include "Sonic.h"

int Sonic::frameCount(CharacterRow row) const
{
    static const int frames[] = { 1, 12, 8, 8, 10, 4, 8, 1, 10 };
    return frames[row];
}
