#include "OptionsState.h"
#include "Game.h"
#include "MenuState.h"
#include "PlayState.h"
#include <cstdio>

OptionsState::OptionsState(Game& owner) : GameState(owner), practiceLevel(1)
{
    for (int i = 0; i < 7; i++) list.add("");
    refreshLabels();
}

void OptionsState::refreshLabels()
{
    const Settings& s = game.settings();
    char text[64];
    list.setLabel(0, s.musicOn ? "MUSIC: ON" : "MUSIC: OFF");
    std::snprintf(text, sizeof(text), "MUSIC VOLUME: %d", s.musicVolume);
    list.setLabel(1, text);
    list.setLabel(2, s.sfxOn ? "SOUND: ON" : "SOUND: OFF");
    std::snprintf(text, sizeof(text), "SOUND VOLUME: %d", s.sfxVolume);
    list.setLabel(3, text);
    list.setLabel(4, s.oneHitEnemies ? "ENEMY HP: RUBRIC (1 HIT)" : "ENEMY HP: MANUAL (2-5)");
    if (practiceLevel == Level::BOSS_NUMBER) list.setLabel(5, "PRACTICE: BOSS");
    else
    {
        std::snprintf(text, sizeof(text), "PRACTICE: LEVEL %d", practiceLevel);
        list.setLabel(5, text);
    }
    list.setLabel(6, "BACK");
}

void OptionsState::update()
{
    Settings& s = game.settings();
    const Input& in = game.input();
    int chosen = list.update(in, game.audio());
    int side = in.pressed(sf::Keyboard::Right) ? 1 : (in.pressed(sf::Keyboard::Left) ? -1 : 0);
    int row = list.current();

    if (row == 0 && (chosen == 0 || side)) s.musicOn = !s.musicOn;
    if (row == 1 && side) s.musicVolume += side * 10;
    if (row == 2 && (chosen == 2 || side)) s.sfxOn = !s.sfxOn;
    if (row == 3 && side) { s.sfxVolume += side * 10; game.audio().play(SND_RING); }
    if (row == 4 && (chosen == 4 || side)) s.oneHitEnemies = !s.oneHitEnemies;
    if (row == 5 && side) practiceLevel = (practiceLevel - 1 + side + 4) % 4 + 1;

    if (s.musicVolume < 0) s.musicVolume = 0;
    if (s.musicVolume > 100) s.musicVolume = 100;
    if (s.sfxVolume < 0) s.sfxVolume = 0;
    if (s.sfxVolume > 100) s.sfxVolume = 100;
    game.audio().refresh();
    refreshLabels();

    if (chosen == 5)
    {
        s.save();
        game.session().startNew("PRACTICE");
        game.session().level = practiceLevel;
        game.session().practice = true;
        game.change(new PlayState(game, false));
    }
    else if (chosen == 6 || in.pressed(sf::Keyboard::Escape))
    {
        s.save();
        game.change(new MenuState(game));
    }
}

void OptionsState::draw(Canvas& canvas)
{
    canvas.draw(game.assets().texture(TEX_BG_MENU), sf::IntRect(0, 0, 1600, 900), 0, 0);
    game.font().drawCentered(canvas, "OPTIONS", 130, 8, FONT_CYAN);
    list.draw(canvas, game.font(), 270);
    game.font().drawCentered(canvas, "LEFT / RIGHT TO CHANGE - ENTER TO SELECT - ESC BACK", 760, 2, FONT_WHITE);
}
