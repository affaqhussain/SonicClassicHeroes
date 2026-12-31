#include "TileMap.h"
#include "Canvas.h"
#include "Assets.h"
#include <cmath>
#include <fstream>

TileMap::TileMap() : cells(0), cols(0) {}

TileMap::~TileMap() { delete[] cells; }

bool TileMap::load(const std::string& file)
{
    std::ifstream in(file.c_str());
    std::string lines[Config::ROWS];
    int widest = 0;
    for (int r = 0; r < Config::ROWS; r++)
    {
        if (!std::getline(in, lines[r])) return false;
        if (!lines[r].empty() && lines[r][lines[r].size() - 1] == '\r') lines[r].erase(lines[r].size() - 1);
        if (static_cast<int>(lines[r].size()) > widest) widest = static_cast<int>(lines[r].size());
    }
    delete[] cells;
    cols = widest;
    cells = new char[cols * Config::ROWS];
    for (int r = 0; r < Config::ROWS; r++)
        for (int c = 0; c < cols; c++)
            cells[r * cols + c] = c < static_cast<int>(lines[r].size()) ? lines[r][c] : '.';
    return true;
}

char TileMap::get(int col, int row) const
{
    if (col < 0 || col >= cols) return 'w';              // invisible side walls
    if (row < 0 || row >= Config::ROWS) return '.';      // open sky / bottomless pit
    return cells[row * cols + col];
}

void TileMap::set(int col, int row, char value)
{
    if (col >= 0 && col < cols && row >= 0 && row < Config::ROWS) cells[row * cols + col] = value;
}

bool TileMap::isSolid(int col, int row) const
{
    char t = get(col, row);
    return t == 'w' || t == 'q' || t == 'b' || t == 'k' || t == 'z';
}

bool TileMap::overlapsSolid(const HitBox& box) const
{
    const float T = static_cast<float>(Config::TILE);
    for (int r = static_cast<int>(std::floor(box.y / T)); r <= static_cast<int>(std::floor((box.bottom() - 0.1f) / T)); r++)
        for (int c = static_cast<int>(std::floor(box.x / T)); c <= static_cast<int>(std::floor((box.right() - 0.1f) / T)); c++)
            if (isSolid(c, r)) return true;
    return false;
}

CollisionResult TileMap::move(HitBox& box, float& vx, float& vy) const
{
    CollisionResult result;
    const float T = static_cast<float>(Config::TILE);
    const float maxStep = 16.f;   // move in small steps so fast objects never tunnel

    // ---- horizontal ----
    int steps = static_cast<int>(std::fabs(vx) / maxStep) + 1;
    float dx = vx / steps;
    for (int s = 0; s < steps && dx != 0; s++)
    {
        box.x += dx;
        float edge = dx > 0 ? box.right() - 0.1f : box.x;
        int c = static_cast<int>(std::floor(edge / T));
        bool blocked = false;
        for (int r = static_cast<int>(std::floor(box.y / T)); r <= static_cast<int>(std::floor((box.bottom() - 0.1f) / T)); r++)
            if (isSolid(c, r)) blocked = true;
        if (blocked)
        {
            box.x = dx > 0 ? c * T - box.w : (c + 1) * T;
            vx = 0;
            result.hitWall = true;
            break;
        }
    }

    // ---- vertical ----
    steps = static_cast<int>(std::fabs(vy) / maxStep) + 1;
    float dy = vy / steps;
    for (int s = 0; s < steps && dy != 0; s++)
    {
        float oldBottom = box.bottom();
        box.y += dy;
        int left = static_cast<int>(std::floor(box.x / T));
        int right = static_cast<int>(std::floor((box.right() - 0.1f) / T));
        if (dy > 0)
        {
            int r = static_cast<int>(std::floor((box.bottom() - 0.001f) / T));
            bool landed = false;
            for (int c = left; c <= right; c++)
            {
                char t = get(c, r);
                bool platform = (t == '-' && oldBottom <= r * T + 0.5f);
                if (isSolid(c, r) || platform)
                {
                    landed = true;
                    if (t == 'k') result.hitSpike = true;
                    if (t == 'z') result.hitSpring = true;
                }
            }
            if (landed)
            {
                box.y = r * T - box.h;
                vy = 0;
                result.onGround = true;
                break;
            }
        }
        else
        {
            int r = static_cast<int>(std::floor(box.y / T));
            bool bumped = false;
            for (int c = left; c <= right; c++)
                if (isSolid(c, r)) bumped = true;
            if (bumped)
            {
                box.y = (r + 1) * T;
                vy = 0;
                break;
            }
        }
        if (box.y < 0) { box.y = 0; vy = 0; break; }
    }
    return result;
}

void TileMap::draw(Canvas& canvas, const Assets& assets, int theme, float cameraX) const
{
    const int T = Config::TILE;
    int first = static_cast<int>(cameraX) / T;
    int last = first + Config::SCREEN_W / T + 1;
    for (int r = 0; r < Config::ROWS; r++)
        for (int c = first; c <= last && c < cols; c++)
        {
            int column = -1;
            switch (get(c, r))
            {
                case 'w': column = (r > 0 && get(c, r - 1) == 'w') ? 1 : 0; break;
                case 'q': column = 2; break;
                case 'b': column = 3; break;
                case '-': column = 4; break;
                case 'k': column = 5; break;
                case 'c': column = 6; break;
                default: break;
            }
            if (column >= 0)
                canvas.draw(assets.texture(TEX_TILES), sf::IntRect(column * T, theme * T, T, T),
                            c * T - cameraX, static_cast<float>(r * T));
            if (get(c, r) == 'z')   // spring art is 16x8 -> drawn twice as large
                canvas.draw(assets.texture(TEX_ITEMS), sf::IntRect(16, 3 * 64 + 32, 32, 32),
                            c * T - cameraX, static_cast<float>(r * T), 2.f, 2.f);
        }
}
