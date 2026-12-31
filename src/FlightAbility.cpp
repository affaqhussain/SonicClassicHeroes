#include "FlightAbility.h"
#include "Character.h"
#include "Controls.h"
#include "World.h"

FlightAbility::FlightAbility()
    : remaining(Config::FLIGHT_FRAMES), capacity(Config::FLIGHT_FRAMES), flying(false), soundTimer(0) {}

void FlightAbility::reset()
{
    flying = false;
    remaining = capacity;
}

void FlightAbility::addBonus(int frames)
{
    capacity = Config::FLIGHT_FRAMES + frames;
    remaining = capacity;
}

void FlightAbility::removeBonus()
{
    capacity = Config::FLIGHT_FRAMES;
    if (remaining > capacity) remaining = capacity;
}

void FlightAbility::update(Character& owner, const Controls& controls, World& world)
{
    if (owner.isOnGround())
    {
        reset();
        return;
    }
    if (controls.jumpPressed && remaining > 0) flying = true;
    if (controls.down) flying = false;
    if (!flying) return;

    float rise = owner.velocityY();
    if (controls.jumpHeld)
    {
        rise -= 1.4f;
        if (rise < -5.f) rise = -5.f;
    }
    else if (rise > 1.5f) rise = 1.5f;
    owner.setVelocity(owner.velocityX(), rise);
    owner.cancelBall();

    if (owner.isPlayer() && --soundTimer <= 0)
    {
        world.audio().play(SND_FLYING);
        soundTimer = 18;
    }
    if (--remaining <= 0)
    {
        flying = false;
        if (owner.isPlayer()) world.audio().play(SND_TIRED);
    }
}
