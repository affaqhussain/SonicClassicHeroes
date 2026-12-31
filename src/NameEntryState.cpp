#include "NameEntryState.h"
#include "Game.h"
#include "MenuState.h"
#include "PlayState.h"

void NameEntryState::update()
{
    clock++;
    const Input& in = game.input();
    const std::size_t maxLength = 12;

    for (int k = sf::Keyboard::A; k <= sf::Keyboard::Z; k++)
        if (in.pressed(static_cast<sf::Keyboard::Key>(k)) && name.size() < maxLength)
            name += static_cast<char>('A' + (k - sf::Keyboard::A));
    for (int k = sf::Keyboard::Num0; k <= sf::Keyboard::Num9; k++)
        if (in.pressed(static_cast<sf::Keyboard::Key>(k)) && name.size() < maxLength)
            name += static_cast<char>('0' + (k - sf::Keyboard::Num0));

    if (in.pressed(sf::Keyboard::BackSpace) && !name.empty()) name.erase(name.size() - 1);
    if (in.pressed(sf::Keyboard::Escape)) game.change(new MenuState(game));
    if (in.pressed(sf::Keyboard::Enter) && !name.empty())
    {
        game.session().startNew(name);
        game.saves().erase();
        game.change(new PlayState(game, false));
    }
}

void NameEntryState::draw(Canvas& canvas)
{
    canvas.draw(game.assets().texture(TEX_BG_MENU), sf::IntRect(0, 0, 1600, 900), 0, 0);
    game.font().drawCentered(canvas, "ENTER YOUR NAME", 220, 6, FONT_YELLOW);
    game.font().drawCentered(canvas, name + ((clock / 30) % 2 == 0 ? "_" : " "), 380, 7, FONT_WHITE);
    game.font().drawCentered(canvas, "ENTER = START    BACKSPACE = DELETE    ESC = BACK", 560, 2, FONT_CYAN);
    game.font().drawCentered(canvas, "ARROWS MOVE - SPACE JUMP - DOWN ROLL - X PUNCH", 660, 2, FONT_WHITE);
    game.font().drawCentered(canvas, "Z SWITCH HERO - ESC PAUSE", 690, 2, FONT_WHITE);
}
