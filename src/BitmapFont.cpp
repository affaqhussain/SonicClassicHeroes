#include "BitmapFont.h"
#include "Assets.h"
#include "Canvas.h"
#include "Config.h"
#include <cctype>

void BitmapFont::draw(Canvas& canvas, const std::string& text, float x, float y, int scale, FontColor color) const
{
    for (std::size_t i = 0; i < text.size(); i++)
    {
        int c = std::toupper(static_cast<unsigned char>(text[i]));
        if (c <= 32 || c >= 96) continue;
        canvas.draw(assets.texture(TEX_FONT), sf::IntRect((c - 32) * 6, color * 8, 6, 8),
                    x + static_cast<float>(i * 6 * scale), y, static_cast<float>(scale), static_cast<float>(scale));
    }
}

void BitmapFont::drawCentered(Canvas& canvas, const std::string& text, float y, int scale, FontColor color) const
{
    draw(canvas, text, static_cast<float>((Config::SCREEN_W - width(text, scale)) / 2), y, scale, color);
}
