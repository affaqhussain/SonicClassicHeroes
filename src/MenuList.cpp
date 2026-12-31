#include "MenuList.h"
#include "Input.h"
#include "Canvas.h"
#include "BitmapFont.h"
#include "AudioManager.h"

void MenuList::add(const std::string& label, bool isEnabled)
{
    if (count >= MAX_ITEMS) return;
    labels[count] = label;
    enabled[count] = isEnabled;
    count++;
}

int MenuList::update(const Input& input, AudioManager& audio)
{
    int step = input.pressed(sf::Keyboard::Down) ? 1 : (input.pressed(sf::Keyboard::Up) ? -1 : 0);
    if (step != 0)
    {
        do selected = (selected + step + count) % count;
        while (!enabled[selected]);
        audio.play(SND_MENU);
    }
    if (input.confirmPressed() && enabled[selected])
    {
        audio.play(SND_SELECT);
        return selected;
    }
    return -1;
}

void MenuList::draw(Canvas& canvas, const BitmapFont& font, float top, int scale) const
{
    for (int i = 0; i < count; i++)
    {
        FontColor color = !enabled[i] ? FONT_GRAY : (i == selected ? FONT_YELLOW : FONT_WHITE);
        std::string label = i == selected ? "> " + labels[i] + " <" : labels[i];
        font.drawCentered(canvas, label, top + i * (scale * 13.f), scale, color);
    }
}
