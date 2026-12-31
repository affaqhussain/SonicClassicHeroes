#ifndef MENULIST_H
#define MENULIST_H
#include <string>

class Input;
class Canvas;
class BitmapFont;
class AudioManager;

// A vertical list of choices, reused by the menus.
class MenuList
{
private:
    static const int MAX_ITEMS = 10;
    std::string labels[MAX_ITEMS];
    bool enabled[MAX_ITEMS];
    int count;
    int selected;

public:
    MenuList() : count(0), selected(0) {}
    void add(const std::string& label, bool isEnabled = true);
    void setLabel(int i, const std::string& label) { labels[i] = label; }
    int update(const Input& input, AudioManager& audio);   // index chosen, or -1
    void draw(Canvas& canvas, const BitmapFont& font, float top, int scale = 4) const;
    int current() const { return selected; }
};

#endif
