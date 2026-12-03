#include "game/ScoreKeeper.hpp"

#include "core/Config.hpp"

#include <algorithm>
#include <cmath>

namespace ark
{
void ScoreKeeper::reset(float scoreFactor)
{
    m_score  = 0;
    m_lives  = config::StartingLives;
    m_combo  = 0;
    m_factor = scoreFactor;
}

int ScoreKeeper::multiplier() const
{
    // x1 for the first three bricks in a row, then +1 per three bricks, up to x5.
    return std::min(5, 1 + std::max(0, m_combo - 1) / 3);
}

int ScoreKeeper::brickDestroyed(int toughness)
{
    ++m_combo;
    return addBonus(50 * toughness * multiplier());
}

int ScoreKeeper::addBonus(int basePoints)
{
    const int points = static_cast<int>(std::lround(static_cast<float>(basePoints) * m_factor));
    m_score += points;
    return points;
}

void ScoreKeeper::loseLife()
{
    m_lives = std::max(0, m_lives - 1);
    m_combo = 0;
}
} // namespace ark
