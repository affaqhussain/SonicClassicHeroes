#ifndef CANVAS_H
#define CANVAS_H
#include <SFML/Graphics.hpp>

// The only class that draws to the window. Coordinates are in 1200x896 "game pixels".
class Canvas
{
private:
    sf::RenderWindow& window;
    sf::Sprite sprite;
    float zoom;

public:
    Canvas(sf::RenderWindow& target, float windowScale) : window(target), zoom(windowScale) {}

    // flip = mirror horizontally (used for characters facing left)
    void draw(const sf::Texture& texture, const sf::IntRect& area, float x, float y,
              float scaleX = 1.f, float scaleY = 1.f, bool flip = false);
};

#endif
