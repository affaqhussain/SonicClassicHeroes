#ifndef GAMESTATE_H
#define GAMESTATE_H

class Game;
class Canvas;

// Abstract screen of the game (State pattern).
class GameState
{
protected:
    Game& game;

public:
    explicit GameState(Game& owner) : game(owner) {}
    virtual ~GameState() {}
    virtual void update() = 0;
    virtual void draw(Canvas& canvas) = 0;
    virtual void onWindowClose() {}
    virtual void onFocusLost() {}
};

#endif
