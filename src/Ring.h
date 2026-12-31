#ifndef RING_H
#define RING_H
#include "Collectible.h"

class Ring : public Collectible
{
public:
    Ring(int identifier, int col, int row);
    void onCollect(World& world);
    void draw(Canvas& canvas, World& world) const;
};

#endif
