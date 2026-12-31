#ifndef ABILITY_H
#define ABILITY_H

class Character;
class Controls;
class World;

// A special power. Characters are COMPOSED of abilities, so the cheat-code hero can own several.
class Ability
{
public:
    virtual ~Ability() {}
    virtual void update(Character& owner, const Controls& controls, World& world) = 0;
    virtual void reset() = 0;
};

#endif
