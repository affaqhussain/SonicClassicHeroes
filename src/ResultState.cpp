#include "ResultState.h"
#include "Game.h"
#include "MenuState.h"
#include "PlayState.h"
#include <cstdio>

ResultState::ResultState(Game& owner, Kind result) : GameState(owner), kind(result), delay(30)
{
    Session& run = game.session();
    if (kind == LEVEL_CLEAR)
    {
        list.add("NEXT LEVEL");
        // remember the progress so CONTINUE starts at the next level
        if (!run.practice)
        {
            Session next = run;
            next.level++;
            next.levelStartScore = next.score;
            if (next.hp < Config::START_HP) next.hp = Config::START_HP;
            game.saves().saveLevelStart(next);
        }
    }
    else
    {
        if (!run.practice)
        {
            game.leaderboard().add(run.playerName, run.score);
            game.saves().erase();
        }
        if (kind != VICTORY) list.add("RETRY LEVEL");
    }
    list.add("MAIN MENU");
}

void ResultState::update()
{
    if (delay > 0) { delay--; return; }   // ignore keys still held from the game
    int chosen = list.update(game.input(), game.audio());
    if (chosen < 0) return;

    Session& run = game.session();
    if (chosen == 0 && kind == LEVEL_CLEAR)
    {
        run.level++;
        if (run.hp < Config::START_HP) run.hp = Config::START_HP;
        game.change(new PlayState(game, false));
    }
    else if (chosen == 0 && kind != VICTORY)
    {
        run.score = run.levelStartScore;
        run.hp = Config::START_HP;
        game.change(new PlayState(game, false));
    }
    else game.change(new MenuState(game));
}

void ResultState::draw(Canvas& canvas)
{
    canvas.draw(game.assets().texture(TEX_BG_MENU), sf::IntRect(0, 0, 1600, 900), 0, 0);
    const char* titles[] = { "LEVEL CLEAR!", "GAME OVER", "TIME OVER", "YOU WIN!" };
    FontColor color = (kind == GAME_OVER || kind == TIME_OVER) ? FONT_RED : FONT_YELLOW;
    game.font().drawCentered(canvas, titles[kind], 180, 10, color);
    char line[64];
    std::snprintf(line, sizeof(line), "SCORE: %d", game.session().score);
    game.font().drawCentered(canvas, line, 350, 6, FONT_WHITE);
    if (kind == VICTORY) game.font().drawCentered(canvas, "SOUTH ISLAND IS FREE!", 440, 4, FONT_CYAN);
    list.draw(canvas, game.font(), 560);
}
