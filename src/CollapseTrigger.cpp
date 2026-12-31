#include "CollapseTrigger.h"
#include "World.h"

void CollapseTrigger::update(World& world)
{
    if (triggerColumn < 0) return;
    int heroColumn = static_cast<int>(world.team().leader().hitbox().centerX()) / Config::TILE;
    if (!fired && heroColumn >= triggerColumn && heroColumn < firstColumn)
    {
        fired = true;
        // hand control to Tails (the two heroes swap places)
        while (!world.team().isHyper() && world.team().activeIndex() != 1) world.team().switchCharacter();
        world.showMessage("THE GROUND IS COLLAPSING! TAILS: JUMP, THEN JUMP AGAIN TO FLY", 300);
    }
    if (fired && progress < length && ++clock % 3 == 0)
    {
        for (int row = 11; row < Config::ROWS; row++)
            if (world.map().get(firstColumn + progress, row) != '.') world.breakTile(firstColumn + progress, row);
        progress++;
    }
}
