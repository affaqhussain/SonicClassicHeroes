#ifndef FOLLOWERAI_H
#define FOLLOWERAI_H
#include "Controls.h"

class Character;
class World;

// Simple following logic for the two computer controlled characters.
class FollowerAI
{
private:
    int stuckFrames;
    bool wasJumping;

public:
    FollowerAI() : stuckFrames(0), wasJumping(false) {}
    Controls think(const Character& me, const Character& leader, World& world, int slot);
    bool needsRespawn(const Character& me, const Character& leader) const;
    void reset() { stuckFrames = 0; wasJumping = false; }
};

#endif
