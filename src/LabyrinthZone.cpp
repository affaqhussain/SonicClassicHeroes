#include "LabyrinthZone.h"

LabyrinthZone::LabyrinthZone() { addCollapse(104, 114, 12); }

// acceleration, brake, friction, gravity, jump strength, speed scale
PhysicsProfile LabyrinthZone::physics() const { return PhysicsProfile(0.30f, 0.60f, 0.45f, 0.80f, 16.f, 1.0f); }
