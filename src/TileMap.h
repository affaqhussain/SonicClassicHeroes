#ifndef TILEMAP_H
#define TILEMAP_H
#include <string>
#include "HitBox.h"
#include "Config.h"

class Canvas;
class Assets;

// What happened while a box was moved through the map.
class CollisionResult
{
public:
    bool onGround, hitWall, hitSpike, hitSpring;
    CollisionResult() : onGround(false), hitWall(false), hitSpike(false), hitSpring(false) {}
};

// The game grid.
//   w ground   q block   b breakable wall   - platform (top only)
//   k spikes   z spring  c decoration       . empty
class TileMap
{
private:
    char* cells;
    int cols;

    TileMap(const TileMap&);
    TileMap& operator=(const TileMap&);

public:
    TileMap();
    ~TileMap();

    bool load(const std::string& file);   // every character of the file is kept
    int width() const { return cols; }
    int pixelWidth() const { return cols * Config::TILE; }

    char get(int col, int row) const;
    void set(int col, int row, char value);
    bool isSolid(int col, int row) const;
    bool isSupport(int col, int row) const { return isSolid(col, row) || get(col, row) == '-'; }
    bool overlapsSolid(const HitBox& box) const;

    CollisionResult move(HitBox& box, float& vx, float& vy) const;
    void draw(Canvas& canvas, const Assets& assets, int theme, float cameraX) const;
};

#endif
