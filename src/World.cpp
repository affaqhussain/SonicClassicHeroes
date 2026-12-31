#include "World.h"
#include "Canvas.h"
#include "Input.h"
#include "Settings.h"
#include "Session.h"
#include "Ring.h"
#include "ExtraLife.h"
#include "SpecialBoost.h"
#include "MotoBug.h"
#include "CrabMeat.h"
#include "BatBrain.h"
#include "BeeBot.h"
#include "EggStinger.h"
#include "FlightAbility.h"
#include "PunchAbility.h"
#include <cmath>

World::World(const Assets& a, AudioManager& audio, const Settings& s, Session& run)
    : assetStore(a), sound(audio), settings(s), session(run), level(0), boss(0), gone(0), idCount(0),
      ringsTaken(0), ringsTotal(0), timeLeft(0), frameCounter(0), camera(0), goalX(0), safeX(0), safeBottom(0),
      endTimer(0), status(PLAYING), pending(PLAYING), messageTimer(0), bossHalved(false) {}

World::~World()
{
    delete level;
    delete[] gone;
}

bool World::load(int levelNumber)
{
    delete level;
    level = Level::create(levelNumber);
    if (!tiles.load(assetStore.path(level->file()))) return false;

    enemies.clear(); items.clear(); shots.clear(); effects.clear();
    boss = 0;
    ringsTaken = ringsTotal = 0;
    frameCounter = 0;
    endTimer = 0;
    status = pending = PLAYING;
    bossHalved = false;
    timeLeft = level->timeLimitSeconds() * Config::FPS;
    goalX = static_cast<float>(tiles.pixelWidth() + 1000);

    float startX = 160, startBottom = 11.f * Config::TILE;
    spawnFromMap(startX, startBottom);

    heroes.setActive(0);
    if (session.hp <= 0) session.hp = Config::START_HP;
    heroes.setHp(session.hp);
    heroes.spawn(startX, startBottom);
    safeX = startX;
    safeBottom = startBottom;
    updateCamera();
    showMessage(level->isBossLevel() ? "DEFEAT THE EGG STINGER!" : level->name() + " - GET EVERY RING!", 180);
    sound.playMusic(level->music());
    return true;
}

// Letters and digits in the level file become objects; the cell is then emptied.
void World::spawnFromMap(float& startX, float& startBottom)
{
    bool easy = settings.oneHitEnemies;
    int id = 0;
    for (int c = 0; c < tiles.width(); c++)
        for (int r = 0; r < Config::ROWS; r++)
        {
            char t = tiles.get(c, r);
            bool object = true;
            switch (t)
            {
                case 'r': items.add(new Ring(id++, c, r)); ringsTotal++; break;
                case 'L': items.add(new ExtraLife(id++, c, r)); break;
                case 'S': items.add(new SpecialBoost(id++, c, r)); break;
                case '1': enemies.add(new MotoBug(id++, c, r, easy ? 1 : 2)); break;
                case '2': enemies.add(new CrabMeat(id++, c, r, easy ? 1 : 4)); break;
                case '3': enemies.add(new BatBrain(id++, c, r, easy ? 1 : 3)); break;
                case '4': enemies.add(new BeeBot(id++, c, r, easy ? 1 : 5)); break;
                case 'E':
                    boss = new EggStinger(id++, c, easy ? 20 : 15);
                    enemies.add(boss);
                    break;
                case 'P':
                    startX = c * Config::TILE + 32.f;
                    startBottom = (r + 1.f) * Config::TILE;
                    break;
                case 'G': goalX = c * Config::TILE + 32.f; break;
                default: object = false; break;
            }
            if (object && t != 'G') tiles.set(c, r, '.');
            if (t == 'G') tiles.set(c, r, 'G');   // kept so the goal post can be drawn
        }
    idCount = id;
    delete[] gone;
    gone = new bool[idCount + 1];
    for (int i = 0; i <= idCount; i++) gone[i] = false;
}

Controls World::readControls(const Input& input) const
{
    Controls c;
    c.left = input.down(sf::Keyboard::Left);
    c.right = input.down(sf::Keyboard::Right);
    c.down = input.down(sf::Keyboard::Down);
    c.jumpHeld = input.down(sf::Keyboard::Space) || input.down(sf::Keyboard::Up);
    c.jumpPressed = input.pressed(sf::Keyboard::Space) || input.pressed(sf::Keyboard::Up);
    c.punchPressed = input.pressed(sf::Keyboard::X);
    return c;
}

void World::update(const Input& input)
{
    if (status != PLAYING) return;
    frameCounter++;
    if (messageTimer > 0) messageTimer--;

    for (int i = 0; i < effects.size(); i++) effects.at(i)->update();
    effects.removeDead();

    if (endTimer > 0)   // short pause before the result screen
    {
        if (pending == DIED)
        {
            Character& hero = heroes.leader();
            hero.setPosition(hero.hitbox().x, hero.hitbox().y + (endTimer > 70 ? -6.f : 9.f));
        }
        if (--endTimer == 0)
        {
            status = pending;
            session.hp = heroes.hp();
        }
        return;
    }

    if (input.pressed(sf::Keyboard::Z))
    {
        heroes.switchCharacter();
        sound.play(SND_SELECT);
    }
    if (cheat.update(input)) activateCheat();

    heroes.update(readControls(input), *this);
    updateCamera();
    level->update(*this);

    for (int i = 0; i < enemies.size(); i++)
        if (enemies.at(i)->isAlive()) enemies.at(i)->update(*this);
    for (int i = 0; i < shots.size(); i++) shots.at(i)->update(*this);
    for (int i = 0; i < items.size(); i++) items.at(i)->update();

    resolveCombat();
    collectItems();
    rememberSafeSpot();
    checkEndConditions();

    if (boss && !boss->isAlive()) boss = 0;
    enemies.removeDead();
    shots.removeDead();
    items.removeDead();
    if (timeLeft > 0) timeLeft--;
}

void World::updateCamera()
{
    camera = heroes.leader().hitbox().centerX() - Config::SCREEN_W / 2;
    float limit = static_cast<float>(tiles.pixelWidth() - Config::SCREEN_W);
    if (camera > limit) camera = limit;
    if (camera < 0) camera = 0;
}

void World::rememberSafeSpot()
{
    const Character& hero = heroes.leader();
    if (!hero.isOnGround() || level->isBossLevel()) return;
    const HitBox& b = hero.hitbox();
    int row = static_cast<int>(b.bottom() + 2) / Config::TILE;
    int left = static_cast<int>(b.x - 20) / Config::TILE;
    int right = static_cast<int>(b.right() + 20) / Config::TILE;
    for (int c = left; c <= right; c++)
    {
        char t = tiles.get(c, row);
        if (t != 'w' && t != 'q') return;
        // ground that can collapse is never "safe"
        for (int i = 0; i < level->triggerTotal(); i++)
            if (level->trigger(i).covers(c)) return;
    }
    safeX = b.centerX();
    safeBottom = b.bottom();
}

void World::resolveCombat()
{
    Character& hero = heroes.leader();
    const PunchAbility* punch = hero.punchAbility();

    for (int i = 0; i < enemies.size(); i++)
    {
        Enemy& foe = *enemies.at(i);
        if (!foe.isAlive()) continue;

        // the boss spike hurts in any form
        HitBox spike = foe.spikeBox();
        if (spike.intersects(hero.hitbox())) heroes.damage(spike.centerX(), *this);

        bool punched = punch && punch->isPunching() && punch->fist(hero).intersects(foe.hitbox());
        bool touching = hero.hitbox().intersects(foe.hitbox());

        if (punched || (touching && hero.isAttacking()))
        {
            if (foe.isRecovering()) continue;
            foe.takeHit(hero.isBall() ? hero.ballDamage() : 1, *this);
            if (touching && !hero.isInvincible())
            {
                float away = hero.hitbox().centerX() < foe.hitbox().centerX() ? -1.f : 1.f;
                if (!hero.isOnGround()) hero.bounce(11.f);
                hero.setVelocity(away * 7.f, hero.velocityY());
            }
        }
        else if (touching && !foe.isRecovering())
            heroes.damage(foe.hitbox().centerX(), *this);

        // computer players only flinch
        for (int m = 0; m < 3; m++)
        {
            Character& buddy = heroes.member(m);
            if (&buddy != &hero && !buddy.isPlayer() && !heroes.isHyper() && !buddy.isAttacking()
                && !buddy.isHurtInvincible() && buddy.hitbox().intersects(foe.hitbox()))
                buddy.showHurt(foe.hitbox().centerX());
        }
    }

    for (int i = 0; i < shots.size(); i++)
    {
        Projectile& shot = *shots.at(i);
        if (!shot.isAlive()) continue;
        if (shot.hitbox().intersects(hero.hitbox()))
        {
            heroes.damage(shot.hitbox().centerX(), *this);
            shot.kill();
            continue;
        }
        for (int m = 0; m < 3; m++)   // computer players only flinch
        {
            Character& buddy = heroes.member(m);
            if (&buddy != &hero && !heroes.isHyper() && !buddy.isHurtInvincible() && shot.hitbox().intersects(buddy.hitbox()))
            {
                buddy.showHurt(shot.hitbox().centerX());
                shot.kill();
            }
        }
    }
}

void World::collectItems()
{
    for (int i = 0; i < items.size(); i++)
    {
        Collectible& item = *items.at(i);
        if (item.isAlive() && item.hitbox().intersects(heroes.leader().hitbox()))
        {
            gone[item.getId()] = true;
            item.onCollect(*this);
        }
    }
}

void World::ringCollected(const Collectible& ring)
{
    ringsTaken++;
    session.score += 100;
    sound.play(SND_RING);
    effects.add(new Effect(Effect::SPARKLE, ring.hitbox().centerX(), ring.hitbox().centerY()));
}

void World::enemyDestroyed(Enemy& enemy)
{
    gone[enemy.getId()] = true;
    session.score += enemy.scoreValue();
    sound.play(SND_DESTROY);
    const HitBox& b = enemy.hitbox();
    effects.add(new Effect(Effect::EXPLOSION, b.centerX(), b.centerY()));
    if (enemy.isBoss())
    {
        for (int i = -1; i <= 1; i += 2)
            effects.add(new Effect(Effect::EXPLOSION, b.centerX() + i * 50.f, b.centerY() + i * 25.f));
        sound.play(SND_EXPLOSION);
        shots.clear();
        finish(COMPLETE, 150);
    }
}

void World::breakTile(int col, int row)
{
    char old = tiles.get(col, row);
    if (old == '.' || col < 0 || col >= tiles.width() || row < 0 || row >= Config::ROWS) return;
    tiles.set(col, row, '.');
    float x = col * Config::TILE + 32.f, y = row * Config::TILE + 32.f;
    int colour = level->theme() == 0 ? 0 : (level->theme() == 1 ? 1 : 2);
    effects.add(new Effect(Effect::DEBRIS, x, y, -3.f, -8.f, colour));
    effects.add(new Effect(Effect::DEBRIS, x, y, 3.f, -9.f, colour));
    sound.play(SND_CRUMBLE);
}

void World::finish(Status result, int delay)
{
    if (endTimer > 0 || status != PLAYING) return;
    pending = result;
    endTimer = delay;
}

void World::checkEndConditions()
{
    if (endTimer > 0) return;
    const Character& hero = heroes.leader();

    if (hero.hitbox().y > Config::SCREEN_H)      // bottomless pit = instant death
    {
        heroes.setHp(0);
        sound.play(SND_HURT);
        finish(DIED, 45);
    }
    else if (heroes.hp() <= 0) finish(DIED, 100);
    else if (timeLeft <= 0) finish(TIME_UP, 60);
    else if (hero.hitbox().centerX() >= goalX)
    {
        if (ringsTaken >= ringsTotal)
        {
            sound.play(SND_GOAL);
            session.score += secondsLeft() * 10 + heroes.hp() * 1000;
            finish(COMPLETE, 90);
        }
        else if (messageTimer == 0) showMessage("COLLECT ALL THE RINGS FIRST!", 120);
    }
}

void World::activateCheat()
{
    heroes.activateHyper(*this);
    sound.play(SND_WARP);
    showMessage("OOPS! HYPER HERO FOR 15 SECONDS!", 180);

    for (int i = 0; i < enemies.size(); i++)
    {
        Enemy& foe = *enemies.at(i);
        float x = foe.hitbox().centerX();
        if (!foe.isAlive() || x < camera - 40 || x > camera + Config::SCREEN_W + 40) continue;
        if (foe.isBoss())
        {
            if (!bossHalved) foe.setHealth((foe.health() + 1) / 2);   // boss loses 50%
            bossHalved = true;
        }
        else foe.takeHit(1000, *this);
    }
    shots.clear();
}

int World::score() const { return session.score; }

// -1 = a ring is to the left, +1 = to the right, 0 = none left
int World::nearestRingDirection() const
{
    float hero = heroes.leader().hitbox().centerX();
    float best = 1e9f;
    int direction = 0;
    for (int i = 0; i < items.size(); i++)
    {
        const Collectible* item = items.at(i);
        if (!dynamic_cast<const Ring*>(item)) continue;
        float d = item->hitbox().centerX() - hero;
        if (std::fabs(d) < best)
        {
            best = std::fabs(d);
            direction = d < 0 ? -1 : 1;
        }
    }
    return direction;
}

void World::draw(Canvas& canvas)
{
    // parallax background (moves slower than the level)
    float shift = std::fmod(camera * 0.3f, 1600.f);
    for (float x = -shift; x < Config::SCREEN_W; x += 1600.f)
        canvas.draw(assetStore.texture(level->background()), sf::IntRect(0, 0, 1600, 900), x, 0);

    tiles.draw(canvas, assetStore, level->theme(), camera);

    if (goalX < tiles.pixelWidth())   // goal post: red until all rings are collected
    {
        int frame = ringsTaken >= ringsTotal ? 5 : 4;
        canvas.draw(assetStore.texture(TEX_ITEMS), sf::IntRect(frame * 64 + 8, 3 * 64 + 16, 48, 48),
                    goalX - camera - 72, 11.f * Config::TILE - 144, 3.f, 3.f);
    }

    for (int i = 0; i < items.size(); i++) items.at(i)->draw(canvas, *this);
    for (int i = 0; i < enemies.size(); i++) enemies.at(i)->draw(canvas, *this);
    heroes.draw(canvas, *this);
    for (int i = 0; i < shots.size(); i++) shots.at(i)->draw(canvas, *this);
    for (int i = 0; i < effects.size(); i++) effects.at(i)->draw(canvas, *this);
}

// ---------------- saving ----------------
void World::save(std::ostream& out) const
{
    out << timeLeft << ' ' << ringsTaken << ' ' << safeX << ' ' << safeBottom << ' '
        << heroes.hp() << ' ' << heroes.activeIndex() << ' ' << bossHalved << '\n';

    out << level->triggerTotal();
    for (int i = 0; i < level->triggerTotal(); i++) out << ' ' << level->trigger(i).hasFired();
    out << '\n';

    for (int r = 0; r < Config::ROWS; r++)
    {
        for (int c = 0; c < tiles.width(); c++) out << tiles.get(c, r);
        out << '\n';
    }

    out << idCount << ' ';
    for (int i = 0; i < idCount; i++) out << (gone[i] ? '1' : '0');
    out << '\n';

    out << enemies.size() << '\n';
    for (int i = 0; i < enemies.size(); i++)
        out << enemies.at(i)->getId() << ' ' << enemies.at(i)->health() << '\n';
}

// Must be called right after load() of the same level.
bool World::restore(std::istream& in)
{
    int hp = 0, active = 0, triggerTotal = 0;
    float x = 0, bottom = 0;
    if (!(in >> timeLeft >> ringsTaken >> x >> bottom >> hp >> active >> bossHalved >> triggerTotal)) return false;
    for (int i = 0; i < triggerTotal; i++)
    {
        bool fired = false;
        in >> fired;
        if (i < level->triggerTotal()) level->trigger(i).restore(fired);
    }

    for (int r = 0; r < Config::ROWS; r++)
    {
        std::string line;
        if (!(in >> line) || static_cast<int>(line.size()) != tiles.width()) return false;
        for (int c = 0; c < tiles.width(); c++) tiles.set(c, r, line[c]);
    }

    int count = 0;
    std::string flags;
    if (!(in >> count) || count != idCount) return false;
    if (count > 0 && !(in >> flags)) return false;
    for (int i = 0; i < static_cast<int>(flags.size()) && i < idCount; i++) gone[i] = flags[i] == '1';

    for (int i = 0; i < items.size(); i++)
        if (gone[items.at(i)->getId()]) items.at(i)->kill();
    for (int i = 0; i < enemies.size(); i++)
        if (gone[enemies.at(i)->getId()])
        {
            if (enemies.at(i) == boss) boss = 0;
            enemies.at(i)->kill();
        }
    items.removeDead();
    enemies.removeDead();

    int alive = 0;
    in >> alive;
    for (int n = 0; n < alive; n++)
    {
        int id = 0, health = 1;
        in >> id >> health;
        for (int i = 0; i < enemies.size(); i++)
            if (enemies.at(i)->getId() == id && health > 0) enemies.at(i)->setHealth(health);
    }

    heroes.setHp(hp);
    heroes.setActive(active);
    heroes.spawn(x, bottom);
    safeX = x;
    safeBottom = bottom;
    updateCamera();
    showMessage("GAME LOADED", 120);
    return true;
}
