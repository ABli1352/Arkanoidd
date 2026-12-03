#pragma once

#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>

namespace ark
{
class Paddle
{
public:
    void reset(float width);

    // direction: -1 = left, 0 = stop, +1 = right
    void update(float dt, int direction);

    [[nodiscard]] sf::FloatRect bounds() const;
    [[nodiscard]] sf::Vector2f  center() const;
    [[nodiscard]] float         interpolatedX(float alpha) const;
    [[nodiscard]] float         width() const { return m_width; }
    [[nodiscard]] float         velocity() const { return m_velocity; }

private:
    float m_x         = 400.f; // centre
    float m_previousX = 400.f;
    float m_width     = 120.f;
    float m_velocity  = 0.f;
};
} // namespace ark
