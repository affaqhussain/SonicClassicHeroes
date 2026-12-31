#include "FlyingEnemy.h"
#include <cmath>

void FlyingEnemy::flyTowards(float targetX, float targetY, float speed)
{
    float dx = targetX - box.centerX();
    float dy = targetY - box.centerY();
    float length = std::sqrt(dx * dx + dy * dy);
    if (length < 1.f) return;
    box.x += dx / length * speed;
    box.y += dy / length * speed;
    if (std::fabs(dx) > 4) facing = dx > 0 ? 1 : -1;
}
