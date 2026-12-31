#ifndef HUD_H
#define HUD_H

class Canvas;
class World;
class BitmapFont;
class Assets;

// Score, time, rings, HP, ability gauges and messages.
class HUD
{
private:
    const BitmapFont& font;
    const Assets& assets;

public:
    HUD(const BitmapFont& f, const Assets& a) : font(f), assets(a) {}
    void draw(Canvas& canvas, World& world) const;
};

#endif
