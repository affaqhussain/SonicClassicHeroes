#include "Level.h"
#include "LabyrinthZone.h"
#include "IceCapZone.h"
#include "DeathEggZone.h"
#include "BossZone.h"

void Level::addCollapse(int whenColumn, int firstColumn, int columns)
{
    if (triggerCount < MAX_TRIGGERS) triggers[triggerCount++].set(whenColumn, firstColumn, columns);
}

void Level::update(World& world)
{
    for (int i = 0; i < triggerCount; i++) triggers[i].update(world);
}

Level* Level::create(int number)
{
    switch (number)
    {
        case 1: return new LabyrinthZone();
        case 2: return new IceCapZone();
        case 3: return new DeathEggZone();
        default: return new BossZone();
    }
}
