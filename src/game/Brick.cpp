#include "game/Brick.hpp"

#include <algorithm>
#include <array>

namespace ark
{
Brick::Brick(sf::FloatRect bounds, int hitPoints, int row, int column) :
m_bounds(bounds),
m_hitPoints(hitPoints),
m_maxHitPoints(hitPoints),
m_row(row),
m_column(column)
{
}

bool Brick::hit()
{
    m_flash = 1.f;
    if (isSteel() || m_hitPoints <= 0)
        return false;
    --m_hitPoints;
    return m_hitPoints == 0;
}

void Brick::update(float dt)
{
    m_flash = std::max(0.f, m_flash - dt * 5.f);
    m_age += dt;
}

sf::Color Brick::color() const
{
    if (isSteel())
        return {130, 145, 175};
    if (m_hitPoints >= 3)
        return {255, 60, 90};
    if (m_hitPoints == 2)
        return {255, 160, 40};

    static const std::array<sf::Color, 6> palette = {sf::Color(255, 55, 190),
                                                     sf::Color(180, 85, 255),
                                                     sf::Color(80, 130, 255),
                                                     sf::Color(0, 220, 255),
                                                     sf::Color(40, 255, 165),
                                                     sf::Color(250, 235, 60)};
    return palette[static_cast<std::size_t>(m_row) % palette.size()];
}
} // namespace ark
