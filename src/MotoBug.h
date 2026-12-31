#ifndef MOTOBUG_H
#define MOTOBUG_H
#include "CrawlingEnemy.h"

// Rolls after the player inside its section. HP 2.
class MotoBug : public CrawlingEnemy
{
protected:
    void behave(World& world);

public:
    MotoBug(int identifier, int col, int row, int health);
};

#endif
