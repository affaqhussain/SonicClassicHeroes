#include "Input.h"

Input::Input() : focused(true)
{
    for (int i = 0; i < sf::Keyboard::KeyCount; i++) now[i] = before[i] = false;
}

bool Input::query(sf::Keyboard::Key key) const
{
    return sf::Keyboard::isKeyPressed(key);
}

void Input::update()
{
    for (int i = 0; i < sf::Keyboard::KeyCount; i++)
    {
        before[i] = now[i];
        now[i] = focused && query(static_cast<sf::Keyboard::Key>(i));
    }
}
