#include "Team.h"
#include "Sonic.h"
#include "Tails.h"
#include "Knuckles.h"
#include "World.h"

Team::Team() : hyper(new HyperHero()), active(0), health(Config::START_HP), hyperTimer(0)
{
    members[0] = new Sonic();
    members[1] = new Tails();
    members[2] = new Knuckles();
    members[0]->setPlayer(true);
    hyper->setPlayer(true);
}

Team::~Team()
{
    for (int i = 0; i < SIZE; i++) delete members[i];
    delete hyper;
}

void Team::place(Character& who, const Character& where)
{
    who.standAt(where.hitbox().centerX(), where.hitbox().bottom());
    who.setVelocity(where.velocityX(), where.velocityY());
    who.setFacing(where.facingDirection());
}

void Team::spawn(float centerX, float bottomY)
{
    hyperTimer = 0;
    for (int i = 0; i < SIZE; i++)
    {
        members[i]->resetMotion();
        members[i]->clearBoost();
        members[i]->standAt(centerX, bottomY);
        ai[i].reset();
    }
}

void Team::setActive(int index)
{
    members[active]->setPlayer(false);
    active = index % SIZE;
    members[active]->setPlayer(true);
}

void Team::switchCharacter()
{
    if (hyperTimer > 0) return;
    Character& old = *members[active];
    int next = (active + 1) % SIZE;
    Character& fresh = *members[next];

    // the two characters swap places so the new leader is exactly where you were
    float cx = fresh.hitbox().centerX(), bottom = fresh.hitbox().bottom();
    int hurt = old.hurtFrames();
    place(fresh, old);
    old.standAt(cx, bottom);
    fresh.setHurtFrames(hurt);
    setActive(next);
}

void Team::activateHyper(World& world)
{
    if (hyperTimer == 0)
    {
        hyper->resetMotion();
        place(*hyper, *members[active]);
        // make sure the bigger body does not start inside a wall
        const HitBox start = hyper->hitbox();
        for (int shift = 0; shift <= 64 && world.map().overlapsSolid(hyper->hitbox()); shift += 8)
        {
            hyper->setPosition(start.x - shift, start.y);
            if (world.map().overlapsSolid(hyper->hitbox())) hyper->setPosition(start.x + shift, start.y);
        }
    }
    hyperTimer = Config::BOOST_FRAMES;
}

void Team::update(const Controls& controls, World& world)
{
    for (int i = 0; i < SIZE; i++) members[i]->tickTimers();
    hyper->tickTimers();

    if (hyperTimer > 0 && --hyperTimer == 0)
    {
        place(*members[active], *hyper);
        members[active]->setHurtFrames(Config::INVINCIBLE_FRAMES);
    }
    Character& boss = leader();
    boss.update(controls, world, boss.topSpeed());
    updateFollowers(world);
}

void Team::updateFollowers(World& world)
{
    Character& lead = leader();
    int slot = 0;
    for (int i = 0; i < SIZE; i++)
    {
        if (hyperTimer == 0 && i == active) continue;
        slot++;
        Character& buddy = *members[i];
        if (lead.isFlying())
        {
            // Tails carries the whole team underneath
            buddy.carry(lead.hitbox().centerX() - lead.facingDirection() * 6.f * slot,
                        lead.hitbox().bottom() + 52.f * slot, lead.facingDirection());
            ai[i].reset();
            continue;
        }
        Controls c = ai[i].think(buddy, lead, world, slot);
        float speed = lead.topSpeed() > buddy.topSpeed() ? lead.topSpeed() : buddy.topSpeed();
        buddy.update(c, world, speed + 0.5f);
        bool buried = world.map().overlapsSolid(buddy.hitbox());
        if (buried || ai[i].needsRespawn(buddy, lead))
        {
            buddy.resetMotion();
            buddy.standAt(lead.hitbox().centerX(), lead.hitbox().bottom());
            ai[i].reset();
        }
    }
}

void Team::damage(float fromX, World& world)
{
    Character& hero = leader();
    if (hero.isHurtInvincible() || hero.isInvincible() || health <= 0) return;
    health--;
    hero.showHurt(fromX);
    world.audio().play(SND_HURT);
}

void Team::addHealth()
{
    if (health < Config::MAX_HP) health++;
}

void Team::draw(Canvas& canvas, World& world) const
{
    for (int i = SIZE - 1; i >= 0; i--)
        if (hyperTimer > 0 || i != active) members[i]->draw(canvas, world);
    leader().draw(canvas, world);
}
