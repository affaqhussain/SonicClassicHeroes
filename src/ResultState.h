#ifndef RESULTSTATE_H
#define RESULTSTATE_H
#include "GameState.h"
#include "MenuList.h"

// Level clear, game over, time over and victory screens.
class ResultState : public GameState
{
public:
    enum Kind { LEVEL_CLEAR, GAME_OVER, TIME_OVER, VICTORY };

private:
    Kind kind;
    MenuList list;
    int delay;

public:
    ResultState(Game& owner, Kind result);
    void update();
    void draw(Canvas& canvas);
};

#endif
