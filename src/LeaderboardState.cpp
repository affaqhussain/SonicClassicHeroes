#include "LeaderboardState.h"
#include "Game.h"
#include "MenuState.h"
#include <cstdio>

void LeaderboardState::update()
{
    if (game.input().confirmPressed() || game.input().pressed(sf::Keyboard::Escape))
        game.change(new MenuState(game));
}

void LeaderboardState::draw(Canvas& canvas)
{
    canvas.draw(game.assets().texture(TEX_BG_MENU), sf::IntRect(0, 0, 1600, 900), 0, 0);
    game.font().drawCentered(canvas, "TOP TEN", 80, 8, FONT_YELLOW);
    const Leaderboard& board = game.leaderboard();
    if (board.size() == 0) game.font().drawCentered(canvas, "NO SCORES YET", 360, 5);
    for (int i = 0; i < board.size(); i++)
    {
        char line[64];
        std::snprintf(line, sizeof(line), "%2d. %-12s %8d", i + 1, board.name(i).substr(0, 12).c_str(), board.score(i));
        game.font().drawCentered(canvas, line, 210.f + i * 55.f, 4, i == 0 ? FONT_CYAN : FONT_WHITE);
    }
    game.font().drawCentered(canvas, "ENTER TO GO BACK", 830, 3, FONT_CYAN);
}
