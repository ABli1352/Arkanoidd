#include "game/Ball.hpp"

#include "core/Config.hpp"
#include "core/MathUtils.hpp"

#include <cmath>

namespace ark
{
void Ball::attach(sf::Vector2f position)
{
    m_position = position;
    m_previous = position;
    m_velocity = {0.f, 0.f};
}

void Ball::launch(float angleFromVertical, float speed)
{
    m_velocity = {std::sin(angleFromVertical) * speed, -std::cos(angleFromVertical) * speed};
}

void Ball::setSpeed(float speed)
{
    m_velocity = math::normalized(m_velocity) * speed;
}

void Ball::enforceMinimumVerticalSpeed()
{
    const float current = speed();
    if (current <= 0.f)
        return;

    const float minimum = current * config::MinVerticalRatio;
    if (std::abs(m_velocity.y) >= minimum)
        return;

    const float signY = m_velocity.y > 0.f ? 1.f : -1.f;
    const float signX = m_velocity.x < 0.f ? -1.f : 1.f;
    m_velocity        = {signX * std::sqrt(current * current - minimum * minimum), signY * minimum};
}

sf::Vector2f Ball::interpolated(float alpha) const
{
    return math::lerp(m_previous, m_position, alpha);
}

float Ball::speed() const
{
    return math::length(m_velocity);
}
} // namespace ark
