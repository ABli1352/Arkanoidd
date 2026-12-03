#pragma once

#include <SFML/System/Vector2.hpp>

namespace ark
{
class Ball
{
public:
    void attach(sf::Vector2f position);
    void launch(float angleFromVertical, float speed);
    void beginStep() { m_previous = m_position; }
    void move(float dt) { m_position += m_velocity * dt; }

    void setPosition(sf::Vector2f position) { m_position = position; }
    void setVelocity(sf::Vector2f velocity) { m_velocity = velocity; }
    void setSpeed(float speed);

    // Keeps the ball from travelling almost horizontally forever.
    void enforceMinimumVerticalSpeed();

    [[nodiscard]] sf::Vector2f position() const { return m_position; }
    [[nodiscard]] sf::Vector2f velocity() const { return m_velocity; }
    [[nodiscard]] sf::Vector2f interpolated(float alpha) const;
    [[nodiscard]] float        speed() const;

private:
    sf::Vector2f m_position;
    sf::Vector2f m_previous;
    sf::Vector2f m_velocity;
};
} // namespace ark
