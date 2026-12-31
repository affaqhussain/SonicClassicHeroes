#ifndef LEADERBOARDSTATE_H
#define LEADERBOARDSTATE_H
#include "GameState.h"

class LeaderboardState : public GameState
{
public:
    explicit LeaderboardState(Game& owner) : GameState(owner) {}
    void update();
    void draw(Canvas& canvas);
};

#endif
