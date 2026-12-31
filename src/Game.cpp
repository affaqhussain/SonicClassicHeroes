#include "Game.h"
#include "MenuState.h"
#include "Config.h"

Game::Game() : sound(assetStore, options), text(assetStore), current(0), pending(0), running(true) {}

Game::~Game()
{
    delete current;
    delete pending;
}

void Game::change(GameState* next)
{
    delete pending;
    pending = next;
}

int Game::play()
{
    if (!assetStore.load()) return 1;
    options.load(assetStore.path("settings.txt"));
    board.load(assetStore.path("leaderboard.txt"));
    saveFile.setFile(assetStore.path("savegame.txt"));

    float zoom = Config::windowScale();
    sf::RenderWindow window(sf::VideoMode(static_cast<unsigned>(Config::SCREEN_W * zoom),
                                          static_cast<unsigned>(Config::SCREEN_H * zoom)),
                            "Sonic Classic Heroes", sf::Style::Close);
    window.setFramerateLimit(Config::FPS);
    Canvas canvas(window, zoom);
    change(new MenuState(*this));

    while (window.isOpen())
    {
        if (pending)
        {
            delete current;
            current = pending;
            pending = 0;
        }

        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                current->onWindowClose();   // save before leaving
                running = false;
            }
            else if (event.type == sf::Event::LostFocus)
            {
                keys.setFocused(false);
                current->onFocusLost();
            }
            else if (event.type == sf::Event::GainedFocus) keys.setFocused(true);
        }

        keys.update();
        current->update();
        if (!running)
        {
            window.close();
            break;
        }

        window.clear();
        current->draw(canvas);
        window.display();
    }
    return 0;
}
