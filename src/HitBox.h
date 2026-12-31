#ifndef HITBOX_H
#define HITBOX_H

// Axis aligned rectangle used for every collision between moving objects.
class HitBox
{
public:
    float x, y, w, h;

    HitBox(float px = 0, float py = 0, float width = 0, float height = 0)
        : x(px), y(py), w(width), h(height) {}

    float right() const { return x + w; }
    float bottom() const { return y + h; }
    float centerX() const { return x + w / 2; }
    float centerY() const { return y + h / 2; }

    bool intersects(const HitBox& o) const
    {
        return w > 0 && o.w > 0 && x < o.right() && right() > o.x && y < o.bottom() && bottom() > o.y;
    }
};

#endif
