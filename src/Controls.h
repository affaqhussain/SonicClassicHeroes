#ifndef CONTROLS_H
#define CONTROLS_H

// What a character is "asked" to do this frame. Filled by the keyboard OR by the follower AI.
class Controls
{
public:
    bool left, right, down, jumpHeld, jumpPressed, punchPressed;

    Controls() : left(false), right(false), down(false), jumpHeld(false), jumpPressed(false), punchPressed(false) {}
};

#endif
