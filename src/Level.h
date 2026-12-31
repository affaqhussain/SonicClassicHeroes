#ifndef LEVEL_H
#define LEVEL_H
#include <string>
#include "PhysicsProfile.h"
#include "CollapseTrigger.h"
#include "Assets.h"

class World;

// Abstract zone. Sub-classes describe the look, the music and the physics.
class Level
{
private:
    static const int MAX_TRIGGERS = 2;
    CollapseTrigger triggers[MAX_TRIGGERS];
    int triggerCount;

protected:
    void addCollapse(int whenColumn, int firstColumn, int columns);

public:
    Level() : triggerCount(0) {}
    virtual ~Level() {}

    virtual std::string name() const = 0;
    virtual std::string file() const = 0;
    virtual int theme() const = 0;
    virtual TextureId background() const = 0;
    virtual std::string music() const = 0;
    virtual PhysicsProfile physics() const = 0;
    virtual int timeLimitSeconds() const = 0;
    virtual bool isBossLevel() const { return false; }

    void update(World& world);
    int triggerTotal() const { return triggerCount; }
    CollapseTrigger& trigger(int i) { return triggers[i]; }

    static Level* create(int number);   // 1, 2, 3 = zones, 4 = boss
    static const int BOSS_NUMBER = 4;
};

#endif
