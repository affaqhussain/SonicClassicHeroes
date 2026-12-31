#include "PlayState.h"
#include "Game.h"
#include "MenuState.h"
#include "ResultState.h"

PlayState::PlayState(Game& owner, bool fromSave)
    : GameState(owner), world(owner.assets(), owner.audio(), owner.settings(), owner.session()),
      hud(owner.font(), owner.assets()), paused(false), ready(false)
{
    pauseMenu.add("RESUME");
    pauseMenu.add("RESTART LEVEL");
    pauseMenu.add("SAVE AND QUIT");

    if (fromSave) ready = game.saves().load(game.session(), world);
    else
    {
        game.session().levelStartScore = game.session().score;
        ready = world.load(game.session().level);
    }
}

void PlayState::saveProgress()
{
    if (!ready || game.session().practice || world.state() != World::PLAYING) return;
    if (world.team().hp() <= 0) return;
    game.session().hp = world.team().hp();
    game.saves().save(game.session(), world);
}

void PlayState::update()
{
    if (!ready)   // broken save or missing level file
    {
        game.saves().erase();
        game.change(new MenuState(game));
        return;
    }
    const Input& in = game.input();

    if (in.pressed(sf::Keyboard::Escape) || (!paused && in.pressed(sf::Keyboard::Enter)))
    {
        paused = !paused;
        return;
    }

    if (paused)
    {
        switch (pauseMenu.update(in, game.audio()))
        {
            case 0: paused = false; break;
            case 1:
                game.session().score = game.session().levelStartScore;
                game.change(new PlayState(game, false));
                break;
            case 2:
                saveProgress();
                game.change(new MenuState(game));
                break;
            default: break;
        }
        return;
    }

    world.update(in);

    switch (world.state())
    {
        case World::DIED:    game.change(new ResultState(game, ResultState::GAME_OVER)); break;
        case World::TIME_UP: game.change(new ResultState(game, ResultState::TIME_OVER)); break;
        case World::COMPLETE:
            if (world.currentLevel().isBossLevel())
            {
                game.session().score += world.secondsLeft() * 10 + world.team().hp() * 1000;
                game.change(new ResultState(game, ResultState::VICTORY));
            }
            else game.change(new ResultState(game, ResultState::LEVEL_CLEAR));
            break;
        default: break;
    }
}

void PlayState::draw(Canvas& canvas)
{
    if (!ready) return;
    world.draw(canvas);
    hud.draw(canvas, world);
    if (paused)
    {
        canvas.draw(game.assets().texture(TEX_PANEL), sf::IntRect(0, 0, 64, 64), 0, 0, 19.f, 14.f);
        game.font().drawCentered(canvas, "PAUSED", 240, 9, FONT_CYAN);
        pauseMenu.draw(canvas, game.font(), 400);
    }
}
