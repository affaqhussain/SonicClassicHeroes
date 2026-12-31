#ifndef OPTIONSSTATE_H
#define OPTIONSSTATE_H
#include "GameState.h"
#include "MenuList.h"

// Music / sound toggles and volumes, enemy HP rule, level select.
class OptionsState : public GameState
{
private:
    MenuList list;
    int practiceLevel;

    void refreshLabels();

public:
    explicit OptionsState(Game& owner);
    void update();
    void draw(Canvas& canvas);
};

#endif
