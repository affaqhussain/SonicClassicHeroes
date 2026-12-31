#include "Animation.h"

Animation::Animation(int cellSize) : row(0), frames(1), speed(6), ticks(0), loop(true), cell(cellSize) {}

void Animation::play(int newRow, int frameCount, int ticksPerFrame, bool looping)
{
    if (newRow != row || frameCount != frames) ticks = 0;
    row = newRow;
    frames = frameCount;
    speed = ticksPerFrame < 1 ? 1 : ticksPerFrame;
    loop = looping;
}

sf::IntRect Animation::frame() const
{
    int index = ticks / speed;
    if (loop) index %= frames;
    else if (index >= frames) index = frames - 1;
    return sf::IntRect(index * cell, row * cell, cell, cell);
}
