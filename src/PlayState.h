#ifndef PLAYSTATE_H
#define PLAYSTATE_H
#include "GameState.h"
#include "World.h"
#include "HUD.h"
#include "MenuList.h"

// The actual gameplay screen, including the pause menu.
class PlayState : public GameState
{
private:
    World world;
    HUD hud;
    MenuList pauseMenu;
    bool paused;
    bool ready;

    void saveProgress();

public:
    PlayState(Game& owner, bool fromSave);
    void update();
    void draw(Canvas& canvas);
    void onWindowClose() { saveProgress(); }
    void onFocusLost() { paused = true; }

    World& currentWorld() { return world; }
};

#endif
