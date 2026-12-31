#ifndef ENEMY_H
#define ENEMY_H
#include "Entity.h"
#include "Animation.h"
#include "Assets.h"

// Abstract enemy. update() is a template method that calls the virtual behave().
class Enemy : public Entity
{
private:
    int id;

protected:
    Animation anim;
    int hp, maxHp;
    int invulnerable;
    float homeX, homeY;
    int facing;
    int artFacing;   // direction the sprite art looks

    virtual void behave(World& world) = 0;

public:
    Enemy(int identifier, float x, float y, float w, float h, int health);

    void update(World& world);
    void draw(Canvas& canvas, World& world) const;

    // returns true if the hit destroyed the enemy
    virtual bool takeHit(int damage, World& world);
    virtual bool isBoss() const { return false; }
    virtual HitBox spikeBox() const { return HitBox(); }   // part that hurts even a ball
    virtual int scoreValue() const { return 500; }

    int getId() const { return id; }
    int health() const { return hp; }
    int maxHealth() const { return maxHp; }
    void setHealth(int value) { hp = value; }
    bool isRecovering() const { return invulnerable > 0; }
};

#endif
