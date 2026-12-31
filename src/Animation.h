#ifndef ANIMATION_H
#define ANIMATION_H
#include <SFML/Graphics.hpp>

// Plays one row of a sprite atlas. Used by players, enemies, items and effects.
class Animation
{
private:
    int row, frames, speed, ticks;
    bool loop;
    int cell;

public:
    explicit Animation(int cellSize = 64);
    void play(int newRow, int frameCount, int ticksPerFrame, bool looping = true);
    void update() { ticks++; }
    bool finished() const { return !loop && ticks >= frames * speed; }
    sf::IntRect frame() const;
};

#endif
