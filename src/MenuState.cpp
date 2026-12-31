#include "MenuState.h"
#include "Game.h"
#include "NameEntryState.h"
#include "OptionsState.h"
#include "LeaderboardState.h"
#include "PlayState.h"

MenuState::MenuState(Game& owner) : GameState(owner), scroll(0)
{
    bool hasSave = game.saves().exists();
    list.add("NEW GAME");
    list.add("CONTINUE", hasSave);
    list.add("OPTIONS");
    list.add("LEADERBOARD");
    list.add("EXIT");
    runners[0].play(ROW_RUN, 8, 4);
    runners[1].play(ROW_RUN, 8, 4);
    runners[2].play(ROW_RUN, 8, 4);
    game.audio().playMusic("title.wav");
}

void MenuState::update()
{
    for (int i = 0; i < 3; i++) runners[i].update();
    scroll += 4;
    if (scroll > Config::SCREEN_W + 600) scroll = 0;

    switch (list.update(game.input(), game.audio()))
    {
        case 0: game.change(new NameEntryState(game)); break;
        case 1: game.change(new PlayState(game, true)); break;
        case 2: game.change(new OptionsState(game)); break;
        case 3: game.change(new LeaderboardState(game)); break;
        case 4: game.quit(); break;
        default: break;
    }
}

void MenuState::draw(Canvas& canvas)
{
    canvas.draw(game.assets().texture(TEX_BG_MENU), sf::IntRect(0, 0, 1600, 900), 0, 0);
    game.font().drawCentered(canvas, "SONIC", 80, 14, FONT_CYAN);
    game.font().drawCentered(canvas, "CLASSIC HEROES", 215, 7, FONT_YELLOW);
    list.draw(canvas, game.font(), 340);

    const TextureId who[3] = { TEX_SONIC, TEX_TAILS, TEX_KNUCKLES };
    for (int i = 0; i < 3; i++)
        canvas.draw(game.assets().texture(who[i]), runners[i].frame(), scroll - 200 - i * 120.f, 690, 2.5f, 2.5f);
    game.font().drawCentered(canvas, "UP / DOWN TO CHOOSE - ENTER TO SELECT", 858, 2, FONT_WHITE);
}
