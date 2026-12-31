#ifndef BEEBOT_H
#define BEEBOT_H
#include "FlyingEnemy.h"

// Flies in a zig-zag across its section and shoots every 5 seconds. HP 5.
class BeeBot : public FlyingEnemy
{
private:
    int clock;
    int shootTimer;

protected:
    void behave(World& world);

public:
    BeeBot(int identifier, int col, int row, int health);
};

#endif
