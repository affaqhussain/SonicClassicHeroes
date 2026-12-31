#ifndef BATBRAIN_H
#define BATBRAIN_H
#include "FlyingEnemy.h"

// Hangs still until the player is near, then follows slowly. HP 3.
class BatBrain : public FlyingEnemy
{
private:
    bool awake;

protected:
    void behave(World& world);

public:
    BatBrain(int identifier, int col, int row, int health);
};

#endif
