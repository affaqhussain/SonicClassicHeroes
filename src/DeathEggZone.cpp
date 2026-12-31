#include "DeathEggZone.h"

DeathEggZone::DeathEggZone()
{
    addCollapse(90, 100, 11);
    addCollapse(210, 220, 13);
}

// acceleration, brake, friction, gravity, jump strength, speed scale
PhysicsProfile DeathEggZone::physics() const { return PhysicsProfile(0.20f, 0.45f, 0.30f, 0.42f, 12.8f, 0.75f); }
