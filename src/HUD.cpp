#include "HUD.h"
#include "World.h"
#include "Canvas.h"
#include "BitmapFont.h"
#include "FlightAbility.h"
#include <cstdio>
#include <string>

static std::string number(int value)
{
    char text[24];
    std::snprintf(text, sizeof(text), "%d", value);
    return text;
}

void HUD::draw(Canvas& canvas, World& world) const
{
    Team& team = world.team();
    const Character& hero = team.leader();
    canvas.draw(assets.texture(TEX_PANEL), sf::IntRect(0, 0, 64, 64), 10, 10, 6.0f, 2.3f);

    font.draw(canvas, "SCORE " + number(world.score()), 22, 20, 3, FONT_YELLOW);

    int seconds = world.secondsLeft();
    char clock[32];
    std::snprintf(clock, sizeof(clock), "TIME %d:%02d", seconds / 60, seconds % 60);
    font.draw(canvas, clock, 22, 50, 3, seconds < 30 ? FONT_RED : FONT_WHITE);

    std::string hp = "HP ";
    font.draw(canvas, hp, 22, 80, 3, FONT_WHITE);
    for (int i = 0; i < team.hp(); i++)   // little red blocks
        font.draw(canvas, "=", static_cast<float>(76 + i * 22), 80, 4, FONT_RED);

    if (!world.currentLevel().isBossLevel())
    {
        std::string rings = "RINGS " + number(world.rings()) + "/" + number(world.totalRings());
        font.draw(canvas, rings, 22, 110, 3, world.rings() >= world.totalRings() ? FONT_CYAN : FONT_YELLOW);

        int left = world.totalRings() - world.rings();
        int direction = world.nearestRingDirection();
        if (left > 0 && left <= 12 && direction != 0)   // helps finding the last rings
            font.draw(canvas, direction < 0 ? "<< RING" : "RING >>",
                      static_cast<float>(direction < 0 ? 22 : 1040), 170, 3, FONT_CYAN);
    }

    std::string who = hero.name();
    font.draw(canvas, who, static_cast<float>(Config::SCREEN_W - 20 - font.width(who, 4)), 18, 4, FONT_CYAN);

    float y = 56;
    if (team.isHyper())
    {
        std::string text = "HYPER " + number(team.hyperSeconds());
        font.draw(canvas, text, static_cast<float>(Config::SCREEN_W - 20 - font.width(text, 3)), y, 3, FONT_YELLOW);
        y += 30;
    }
    else if (hero.hasBoost())
    {
        std::string text = "BOOST " + number(hero.boostSeconds());
        font.draw(canvas, text, static_cast<float>(Config::SCREEN_W - 20 - font.width(text, 3)), y, 3, FONT_YELLOW);
        y += 30;
    }
    if (hero.flightAbility())
    {
        const FlightAbility* flight = hero.flightAbility();
        std::string text = "FLIGHT " + number((flight->framesLeft() + Config::FPS - 1) / Config::FPS);
        font.draw(canvas, text, static_cast<float>(Config::SCREEN_W - 20 - font.width(text, 3)), y, 3, FONT_WHITE);
    }

    const Enemy* boss = world.bossEnemy();
    if (boss)
    {
        font.drawCentered(canvas, "EGG STINGER  " + number(boss->health()) + "/" + number(boss->maxHealth()), 24, 3, FONT_RED);
        std::string bar(static_cast<std::size_t>(boss->health()), '=');
        font.drawCentered(canvas, bar, 52, 4, FONT_RED);
    }

    if (world.hasMessage())
    {
        const std::string& text = world.currentMessage();
        int scale = font.width(text, 3) > Config::SCREEN_W - 40 ? 2 : 3;
        font.drawCentered(canvas, text, 220, scale, FONT_YELLOW);
    }
}
