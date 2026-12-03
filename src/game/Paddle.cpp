#include "game/Paddle.hpp"

#include "core/Config.hpp"
#include "core/MathUtils.hpp"

#include <algorithm>

namespace ark
{
void Paddle::reset(float width)
{
    m_width     = width;
    m_x         = config::Width / 2.f;
    m_previousX = m_x;
    m_velocity  = 0.f;
}

void Paddle::update(float dt, int direction)
{
    m_previousX = m_x;

    const float target = static_cast<float>(direction) * config::PaddleSpeed;
    const float step   = config::PaddleAcceleration * dt;
    if (m_velocity < target)
        m_velocity = std::min(m_velocity + step, target);
    else
        m_velocity = std::max(m_velocity - step, target);

    m_x += m_velocity * dt;

    const float minX = config::WallLeft + m_width / 2.f;
    const float maxX = config::WallRight - m_width / 2.f;
    if (m_x < minX || m_x > maxX)
    {
        m_x        = std::clamp(m_x, minX, maxX);
        m_velocity = 0.f;
    }
}

sf::FloatRect Paddle::bounds() const
{
    return {{m_x - m_width / 2.f, config::PaddleY}, {m_width, config::PaddleHeight}};
}

sf::Vector2f Paddle::center() const
{
    return {m_x, config::PaddleY + config::PaddleHeight / 2.f};
}

float Paddle::interpolatedX(float alpha) const
{
    return math::lerp(m_previousX, m_x, alpha);
}
} // namespace ark
