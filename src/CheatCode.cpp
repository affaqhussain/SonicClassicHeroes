#include "CheatCode.h"
#include "Input.h"

bool CheatCode::update(const Input& input)
{
    const sf::Keyboard::Key code[4] = { sf::Keyboard::O, sf::Keyboard::O, sf::Keyboard::P, sf::Keyboard::S };
    if (timeout > 0 && --timeout == 0) matched = 0;

    if (input.pressed(code[matched]))
    {
        matched++;
        timeout = 120;
    }
    else if (input.pressed(sf::Keyboard::O)) { matched = matched >= 2 ? 2 : 1; timeout = 120; }
    else if (input.pressed(sf::Keyboard::P) || input.pressed(sf::Keyboard::S)) matched = 0;

    if (matched == 4)
    {
        matched = 0;
        return true;
    }
    return false;
}
