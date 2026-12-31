#ifndef SESSION_H
#define SESSION_H
#include <string>
#include "Config.h"

// Data that survives from level to level.
class Session
{
public:
    std::string playerName;
    int level;
    int score;
    int levelStartScore;
    int hp;
    bool practice;   // started from Level Select: not saved, not ranked

    Session() : playerName("PLAYER"), level(1), score(0), levelStartScore(0), hp(Config::START_HP), practice(false) {}

    void startNew(const std::string& name)
    {
        *this = Session();
        playerName = name;
    }
};

#endif
