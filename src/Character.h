#ifndef CHARACTER_H
#define CHARACTER_H
#include <string>
#include "Entity.h"
#include "Animation.h"
#include "Controls.h"
#include "Assets.h"
#include "Config.h"

class Ability;
class FlightAbility;
class PunchAbility;

// Rows of every character sprite atlas
enum CharacterRow { ROW_IDLE, ROW_WALK, ROW_RUN, ROW_BALL, ROW_PUSH, ROW_HURT, ROW_AIR, ROW_SPECIAL, ROW_JOG };

// Abstract playable character: shared physics and animation; sub-classes give speed and powers.
class Character : public Entity
{
private:
    Ability* abilities[2];
    int abilityCount;

    Character(const Character&);
    Character& operator=(const Character&);

protected:
    Animation anim;
    FlightAbility* flight;   // null when the character cannot fly
    PunchAbility* punch;     // null when the character cannot punch
    int facing;
    bool onGround, ball, jumping, pushing, player, carried;
    int hurtTimer;           // invincibility after a hit
    int knockTimer;          // controls locked while knocked back
    int boostTimer;

    void giveFlight();
    void givePunch();
    void chooseAnimation();
    virtual int frameCount(CharacterRow row) const = 0;
    virtual void onBoostStart() {}
    virtual void onBoostEnd() {}

public:
    Character();
    virtual ~Character();

    virtual const char* name() const = 0;
    virtual TextureId texture() const = 0;
    virtual float topSpeed() const = 0;
    virtual std::string boostMessage() const = 0;
    virtual float drawScale() const { return 2.f; }
    virtual int ballDamage() const { return 1; }
    virtual bool boostGivesInvincibility() const { return false; }

    void update(const Controls& controls, World& world, float speedLimit);
    void draw(Canvas& canvas, World& world) const;

    void applyBoost();
    void clearBoost();
    void tickTimers();

    void showHurt(float fromX);
    void carry(float centerX, float bottomY, int direction);
    void bounce(float strength);
    void cancelBall() { ball = false; jumping = false; }
    void standAt(float centerX, float bottomY);
    void resetMotion();

    // queries
    bool isPlayer() const { return player; }
    bool isOnGround() const { return onGround; }
    bool isBall() const { return ball; }
    bool isFlying() const;
    bool isPunching() const;
    bool isHurtInvincible() const { return hurtTimer > 0; }
    bool hasBoost() const { return boostTimer > 0; }
    virtual bool isInvincible() const { return boostTimer > 0 && boostGivesInvincibility(); }
    bool isAttacking() const { return ball || isInvincible(); }
    int facingDirection() const { return facing; }
    int boostSeconds() const { return (boostTimer + Config::FPS - 1) / Config::FPS; }
    int hurtFrames() const { return hurtTimer; }
    void setHurtFrames(int frames) { hurtTimer = frames; }
    void setPlayer(bool value) { player = value; }
    void setFacing(int direction) { facing = direction; }
    const FlightAbility* flightAbility() const { return flight; }
    const PunchAbility* punchAbility() const { return punch; }
};

#endif
