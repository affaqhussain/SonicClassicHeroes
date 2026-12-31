#include "BossZone.h"

// acceleration, brake, friction, gravity, jump strength, speed scale
PhysicsProfile BossZone::physics() const { return PhysicsProfile(0.35f, 0.60f, 0.45f, 0.80f, 16.f, 1.0f); }
