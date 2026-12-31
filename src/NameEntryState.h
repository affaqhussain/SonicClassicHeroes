#ifndef NAMEENTRYSTATE_H
#define NAMEENTRYSTATE_H
#include <string>
#include "GameState.h"

// Asks for the player's name before a new game.
class NameEntryState : public GameState
{
private:
    std::string name;
    int clock;

public:
    explicit NameEntryState(Game& owner) : GameState(owner), clock(0) {}
    void update();
    void draw(Canvas& canvas);
};

#endif
