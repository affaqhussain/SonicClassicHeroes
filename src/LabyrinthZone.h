#ifndef LABYRINTHZONE_H
#define LABYRINTHZONE_H
#include "Level.h"

// Level 1 (easy): normal friction and speed.
class LabyrinthZone : public Level
{
public:
    LabyrinthZone();
    std::string name() const { return "LABYRINTH ZONE"; }
    std::string file() const { return "level1.txt"; }
    int theme() const { return 0; }
    TextureId background() const { return TEX_BG_LABYRINTH; }
    std::string music() const { return "labyrinth.ogg"; }
    int timeLimitSeconds() const { return 300; }
    PhysicsProfile physics() const;
};

#endif
