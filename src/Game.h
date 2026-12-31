#ifndef GAME_H
#define GAME_H
#include <SFML/Graphics.hpp>
#include "Assets.h"
#include "Settings.h"
#include "AudioManager.h"
#include "Input.h"
#include "Canvas.h"
#include "BitmapFont.h"
#include "Leaderboard.h"
#include "SaveManager.h"
#include "Session.h"
#include "GameState.h"

// Owns the window, the shared services and the current screen.
class Game
{
private:
    Assets assetStore;
    Settings options;
    AudioManager sound;
    Input keys;
    BitmapFont text;
    Leaderboard board;
    SaveManager saveFile;
    Session run;
    GameState* current;
    GameState* pending;
    bool running;

    Game(const Game&);
    Game& operator=(const Game&);

public:
    Game();
    ~Game();
    int play();

    void change(GameState* next);   // takes ownership; switches after this frame
    void quit() { running = false; }

    const Assets& assets() const { return assetStore; }
    Settings& settings() { return options; }
    AudioManager& audio() { return sound; }
    const Input& input() const { return keys; }
    const BitmapFont& font() const { return text; }
    Leaderboard& leaderboard() { return board; }
    SaveManager& saves() { return saveFile; }
    Session& session() { return run; }
};

#endif
