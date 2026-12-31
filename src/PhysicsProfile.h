#ifndef PHYSICSPROFILE_H
#define PHYSICSPROFILE_H

// How movement feels in a zone.
class PhysicsProfile
{
public:
    float acceleration, brake, friction, gravity, jumpStrength, speedScale;

    PhysicsProfile(float accel, float brakeForce, float frictionForce, float gravityForce, float jump, float speed)
        : acceleration(accel), brake(brakeForce), friction(frictionForce), gravity(gravityForce),
          jumpStrength(jump), speedScale(speed) {}
};

#endif
