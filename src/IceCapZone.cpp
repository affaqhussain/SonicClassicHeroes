#include "IceCapZone.h"

IceCapZone::IceCapZone() { addCollapse(131, 144, 12); }

// acceleration, brake, friction, gravity, jump strength, speed scale
PhysicsProfile IceCapZone::physics() const { return PhysicsProfile(0.48f, 0.65f, 0.07f, 0.80f, 16.f, 1.0f); }
