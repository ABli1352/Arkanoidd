#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Rect.hpp>

namespace ark
{
class Brick
{
public:
    // hitPoints == 0 creates an indestructible steel brick.
    Brick(sf::FloatRect bounds, int hitPoints, int row, int column);

    // Returns true if this hit destroyed the brick.
    bool hit();
    void update(float dt);

    [[nodiscard]] const sf::FloatRect& bounds() const { return m_bounds; }
    [[nodiscard]] sf::Color            color() const;
    [[nodiscard]] bool                 isSteel() const { return m_maxHitPoints == 0; }
    [[nodiscard]] bool                 isDestroyed() const { return !isSteel() && m_hitPoints <= 0; }
    [[nodiscard]] int                  hitPoints() const { return m_hitPoints; }
    [[nodiscard]] int                  maxHitPoints() const { return m_maxHitPoints; }
    [[nodiscard]] int                  row() const { return m_row; }
    [[nodiscard]] int                  column() const { return m_column; }
    [[nodiscard]] float                flash() const { return m_flash; }
    [[nodiscard]] float                age() const { return m_age; }

private:
    sf::FloatRect m_bounds;
    int           m_hitPoints;
    int           m_maxHitPoints;
    int           m_row;
    int           m_column;
    float         m_flash = 0.f;
    float         m_age   = 0.f;
};
} // namespace ark
