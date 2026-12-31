#ifndef EXTRALIFE_H
#define EXTRALIFE_H
#include "Collectible.h"

class ExtraLife : public Collectible
{
public:
    ExtraLife(int identifier, int col, int row);
    void onCollect(World& world);
    void draw(Canvas& canvas, World& world) const;
};

#endif
