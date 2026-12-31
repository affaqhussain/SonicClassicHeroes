#include "Character.h"
#include "FlightAbility.h"
#include "PunchAbility.h"
#include "World.h"
#include <cmath>

Character::Character()
    : Entity(0, 0, 40, 72), abilityCount(0), flight(0), punch(0), facing(1), onGround(false), ball(false),
      jumping(false), pushing(false), player(false), carried(false), hurtTimer(0), knockTimer(0), boostTimer(0)
{
    abilities[0] = abilities[1] = 0;
}

Character::~Character()
{
    for (int i = 0; i < abilityCount; i++) delete abilities[i];
}

void Character::giveFlight()
{
    flight = new FlightAbility();
    abilities[abilityCount++] = flight;
}

void Character::givePunch()
{
    punch = new PunchAbility();
    abilities[abilityCount++] = punch;
}

bool Character::isFlying() const { return flight && flight->isFlying(); }
bool Character::isPunching() const { return punch && punch->isPunching(); }

void Character::update(const Controls& input, World& world, float speedLimit)
{
    const PhysicsProfile& phys = world.physics();
    Controls c = knockTimer > 0 ? Controls() : input;
    carried = false;

    float limit = speedLimit * phys.speedScale;

    // ---- acceleration / deceleration ----
    int wish = (c.right ? 1 : 0) - (c.left ? 1 : 0);
    bool rolling = onGround && c.down;
    if (knockTimer > 0)
    {
        // keep knock-back velocity
    }
    else if (wish != 0 && !rolling)
    {
        facing = wish;
        if (vx * wish < 0) vx += wish * phys.brake;
        else if (std::fabs(vx) < limit) vx += wish * phys.acceleration;
    }
    else
    {
        float slow = rolling ? phys.friction * 0.3f : phys.friction;
        if (!onGround) slow = 0.15f;
        if (std::fabs(vx) <= slow) vx = 0;
        else vx -= vx > 0 ? slow : -slow;
    }
    if (knockTimer == 0)
    {
        if (vx > limit) vx = limit;
        if (vx < -limit) vx = -limit;
    }

    // ---- jumping and gravity ----
    if (c.jumpPressed && onGround)
    {
        vy = -phys.jumpStrength;
        jumping = true;
        onGround = false;
        if (player) world.audio().play(SND_JUMP);
    }
    if (jumping && !c.jumpHeld && vy < -6.f) vy = -6.f;   // short hop when released early
    vy += phys.gravity;
    if (vy > 18.f) vy = 18.f;

    for (int i = 0; i < abilityCount; i++) abilities[i]->update(*this, c, world);

    // ---- collision with the grid ----
    float wantedVx = vx;
    CollisionResult hit = world.map().move(box, vx, vy);
    onGround = hit.onGround;
    pushing = hit.hitWall && onGround && wish != 0 && wantedVx * wish > 0;
    if (onGround) jumping = false;

    if (hit.hitSpring)
    {
        vy = -23.f;
        onGround = false;
        jumping = false;
        if (player) world.audio().play(SND_SPRING);
    }
    if (hit.hitSpike)
    {
        if (player) world.team().damage(box.centerX(), world);
        else if (hurtTimer == 0) showHurt(box.centerX());
    }

    ball = (!onGround && jumping) || rolling || (onGround && c.down);
    chooseAnimation();
}

void Character::chooseAnimation()
{
    float speed = std::fabs(vx);
    int pace = static_cast<int>(9 - speed / 2);
    if (pace < 3) pace = 3;

    if (knockTimer > 0) anim.play(ROW_HURT, frameCount(ROW_HURT), 6);
    else if (isPunching()) anim.play(ROW_SPECIAL, frameCount(ROW_SPECIAL), 3, false);
    else if (isFlying() || carried) anim.play(ROW_AIR, frameCount(ROW_AIR), 4);
    else if (ball) anim.play(ROW_BALL, frameCount(ROW_BALL), 3);
    else if (!onGround) anim.play(ROW_WALK, frameCount(ROW_WALK), 5);
    else if (pushing) anim.play(ROW_PUSH, frameCount(ROW_PUSH), 8);
    else if (speed < 0.3f) anim.play(ROW_IDLE, frameCount(ROW_IDLE), 12);
    else if (speed < 4.f) anim.play(ROW_WALK, frameCount(ROW_WALK), pace);
    else if (speed < 7.5f) anim.play(ROW_JOG, frameCount(ROW_JOG), pace);
    else anim.play(ROW_RUN, frameCount(ROW_RUN), pace);
    anim.update();
}

void Character::draw(Canvas& canvas, World& world) const
{
    float s = drawScale();
    float screenX = box.centerX() - world.cameraX() - 32 * s;
    float screenY = box.bottom() - 60 * s;   // row 60 of a 64px cell is the ground line
    bool blink = hurtTimer > 0 && (hurtTimer / 4) % 2 == 0;
    if (!blink)
        canvas.draw(world.assets().texture(texture()), anim.frame(), screenX, screenY, s, s, facing < 0);

    if (isInvincible() || boostTimer > 0)
    {
        int f = (world.frame() / 4) % 4;
        canvas.draw(world.assets().texture(TEX_SPARKLE), sf::IntRect(f * 48, 0, 48, 48),
                    box.centerX() - world.cameraX() - 24 * s, box.centerY() - 24 * s, s, s);
    }
}

void Character::applyBoost()
{
    boostTimer = Config::BOOST_FRAMES;
    onBoostStart();
}

void Character::clearBoost()
{
    boostTimer = 0;
    onBoostEnd();
}

void Character::tickTimers()
{
    if (hurtTimer > 0) hurtTimer--;
    if (knockTimer > 0) knockTimer--;
    if (boostTimer > 0 && --boostTimer == 0) onBoostEnd();
}

void Character::showHurt(float fromX)
{
    hurtTimer = Config::INVINCIBLE_FRAMES;
    knockTimer = 18;
    vx = box.centerX() < fromX ? -5.f : 5.f;
    vy = -9.f;
    onGround = false;
    cancelBall();
}

void Character::carry(float centerX, float bottomY, int direction)
{
    carried = true;
    standAt(centerX, bottomY);
    vx = vy = 0;
    facing = direction;
    onGround = false;
    cancelBall();
    chooseAnimation();
}

void Character::bounce(float strength)
{
    vy = -strength;
    onGround = false;
}

void Character::standAt(float centerX, float bottomY)
{
    box.x = centerX - box.w / 2;
    box.y = bottomY - box.h;
}

void Character::resetMotion()
{
    vx = vy = 0;
    hurtTimer = knockTimer = 0;
    cancelBall();
    for (int i = 0; i < abilityCount; i++) abilities[i]->reset();
}
