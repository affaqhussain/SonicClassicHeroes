#ifndef BITMAPFONT_H
#define BITMAPFONT_H
#include <string>

class Canvas;
class Assets;

enum FontColor { FONT_WHITE, FONT_YELLOW, FONT_GRAY, FONT_RED, FONT_CYAN };

// Text drawn from a sprite sheet (sf::Text is not on the allowed list).
class BitmapFont
{
private:
    const Assets& assets;

public:
    explicit BitmapFont(const Assets& a) : assets(a) {}
    void draw(Canvas& canvas, const std::string& text, float x, float y, int scale = 3, FontColor color = FONT_WHITE) const;
    void drawCentered(Canvas& canvas, const std::string& text, float y, int scale = 3, FontColor color = FONT_WHITE) const;
    int width(const std::string& text, int scale) const { return static_cast<int>(text.size()) * 6 * scale; }
};

#endif
