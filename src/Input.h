#ifndef INPUT_H
#define INPUT_H
#include <SFML/Window.hpp>

// Keyboard state with "just pressed" detection, built only on Keyboard::isKeyPressed.
class Input
{
private:
    bool now[sf::Keyboard::KeyCount];
    bool before[sf::Keyboard::KeyCount];
    bool focused;

protected:
    virtual bool query(sf::Keyboard::Key key) const;

public:
    Input();
    virtual ~Input() {}
    void update();
    void setFocused(bool value) { focused = value; }
    bool down(sf::Keyboard::Key key) const { return now[key]; }
    bool pressed(sf::Keyboard::Key key) const { return now[key] && !before[key]; }

    bool confirmPressed() const { return pressed(sf::Keyboard::Enter) || pressed(sf::Keyboard::Space); }
};

#endif
