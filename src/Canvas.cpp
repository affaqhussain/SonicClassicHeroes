#include "Canvas.h"

void Canvas::draw(const sf::Texture& texture, const sf::IntRect& area, float x, float y,
                  float scaleX, float scaleY, bool flip)
{
    sprite.setTexture(texture);
    if (flip) sprite.setTextureRect(sf::IntRect(area.left + area.width, area.top, -area.width, area.height));
    else sprite.setTextureRect(area);
    sprite.setScale(scaleX * zoom, scaleY * zoom);
    sprite.setPosition(static_cast<float>(static_cast<int>(x * zoom)), static_cast<float>(static_cast<int>(y * zoom)));
    window.draw(sprite);
}
