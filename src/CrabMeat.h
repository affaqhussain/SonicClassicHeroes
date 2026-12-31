#ifndef CRABMEAT_H
#define CRABMEAT_H
#include "CrawlingEnemy.h"

// Patrols left and right and throws two shots. HP 4.
class CrabMeat : public CrawlingEnemy
{
private:
    int shootTimer;
    int heading;

protected:
    void behave(World& world);

public:
    CrabMeat(int identifier, int col, int row, int health);
};

#endif
