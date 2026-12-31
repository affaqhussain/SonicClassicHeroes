#ifndef SPECIALBOOST_H
#define SPECIALBOOST_H
#include "Collectible.h"

class SpecialBoost : public Collectible
{
public:
    SpecialBoost(int identifier, int col, int row);
    void onCollect(World& world);
    void draw(Canvas& canvas, World& world) const;
};

#endif
