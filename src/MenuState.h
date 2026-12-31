#ifndef MENUSTATE_H
#define MENUSTATE_H
#include "GameState.h"
#include "MenuList.h"
#include "Animation.h"

// Main menu: New Game, Continue, Options, Leaderboard, Exit.
class MenuState : public GameState
{
private:
    MenuList list;
    Animation runners[3];
    float scroll;

public:
    explicit MenuState(Game& owner);
    void update();
    void draw(Canvas& canvas);
};

#endif
