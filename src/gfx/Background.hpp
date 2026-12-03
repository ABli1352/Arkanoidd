#pragma once

#include <SFML/Graphics.hpp>

#include <vector>

namespace ark
{
// Animated dark backdrop: gradient, drifting stars and a scrolling perspective grid.
class Background
{
public:
    Background();

    void update(float dt) { m_time += dt; }
    void draw(sf::RenderTarget& target, sf::Color accent) const;

private:
    struct Star
    {
        sf::Vector2f position;
        float        radius;
        float        speed;
        float        phase;
    };

    std::vector<Star> m_stars;
    float             m_time = 0.f;
};
} // namespace ark
