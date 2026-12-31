#ifndef WORLD_H
#define WORLD_H
#include <iostream>
#include <string>
#include "Config.h"
#include "TileMap.h"
#include "Level.h"
#include "Team.h"
#include "EntityList.h"
#include "Enemy.h"
#include "Collectible.h"
#include "Projectile.h"
#include "Effect.h"
#include "Assets.h"
#include "AudioManager.h"
#include "CheatCode.h"
#include "Canvas.h"


class Input;
class Settings;
class Session;

// One running level: the map, the team and every enemy, item and effect in it.
class World
{
public:
    enum Status { PLAYING, DIED, TIME_UP, COMPLETE };

private:
    const Assets& assetStore;
    AudioManager& sound;
    const Settings& settings;
    Session& session;

    Level* level;
    TileMap tiles;
    Team heroes;
    EntityList<Enemy> enemies;
    EntityList<Collectible> items;
    EntityList<Projectile> shots;
    EntityList<Effect> effects;
    Enemy* boss;               // owned by 'enemies'
    CheatCode cheat;

    bool* gone;                // ids of collected items and destroyed enemies
    int idCount;
    int ringsTaken, ringsTotal;
    int timeLeft;              // frames
    int frameCounter;
    float camera;
    float goalX;
    float safeX, safeBottom;   // last safe standing place (used for saving)
    int endTimer;
    Status status, pending;
    std::string message;
    int messageTimer;
    bool bossHalved;

    World(const World&);
    World& operator=(const World&);

    void spawnFromMap(float& startX, float& startBottom);
    Controls readControls(const Input& input) const;
    void updateCamera();
    void rememberSafeSpot();
    void resolveCombat();
    void collectItems();
    void checkEndConditions();
    void activateCheat();
    void finish(Status result, int delay);

public:
    World(const Assets& a, AudioManager& audio, const Settings& s, Session& run);
    ~World();

    bool load(int levelNumber);
    void update(const Input& input);
    void draw(Canvas& canvas);
    void save(std::ostream& out) const;
    bool restore(std::istream& in);

    // services used by the entities
    TileMap& map() { return tiles; }
    Team& team() { return heroes; }
    AudioManager& audio() { return sound; }
    const Assets& assets() const { return assetStore; }
    PhysicsProfile physics() const { return level->physics(); }
    void addProjectile(Projectile* p) { shots.add(p); }
    void addEffect(Effect* e) { effects.add(e); }
    void breakTile(int col, int row);
    void ringCollected(const Collectible& ring);
    void enemyDestroyed(Enemy& enemy);
    void showMessage(const std::string& text, int frames) { message = text; messageTimer = frames; }

    // information for the HUD and the game states
    const Level& currentLevel() const { return *level; }
    Status state() const { return status; }
    float cameraX() const { return camera; }
    int frame() const { return frameCounter; }
    int secondsLeft() const { return timeLeft / Config::FPS; }
    int rings() const { return ringsTaken; }
    int totalRings() const { return ringsTotal; }
    int score() const;
    const Enemy* bossEnemy() const { return boss; }
    const std::string& currentMessage() const { return message; }
    bool hasMessage() const { return messageTimer > 0; }
    int nearestRingDirection() const;
};

#endif
