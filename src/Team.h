#ifndef TEAM_H
#define TEAM_H
#include "Character.h"
#include "FollowerAI.h"
#include "HyperHero.h"

class Input;

// The three heroes, their shared health, switching, following and the cheat form.
class Team
{
private:
    static const int SIZE = 3;
    Character* members[SIZE];
    HyperHero* hyper;
    FollowerAI ai[SIZE];
    int active;
    int health;
    int hyperTimer;

    Team(const Team&);
    Team& operator=(const Team&);

    static void place(Character& who, const Character& where);
    void updateFollowers(World& world);

public:
    Team();
    ~Team();

    void spawn(float centerX, float bottomY);
    void update(const Controls& controls, World& world);
    void draw(Canvas& canvas, World& world) const;

    void switchCharacter();
    void damage(float fromX, World& world);
    void addHealth();
    void activateHyper(World& world);

    Character& leader() const { return hyperTimer > 0 ? *hyper : *members[active]; }
    Character& member(int i) const { return *members[i]; }
    bool isHyper() const { return hyperTimer > 0; }
    int hyperSeconds() const { return (hyperTimer + Config::FPS - 1) / Config::FPS; }
    int activeIndex() const { return active; }
    void setActive(int index);
    int hp() const { return health; }
    void setHp(int value) { health = value; }
};

#endif
