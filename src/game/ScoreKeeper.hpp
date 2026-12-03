#pragma once

namespace ark
{
class ScoreKeeper
{
public:
    void reset(float scoreFactor);

    // Adds points for a destroyed brick and grows the combo. Returns points awarded.
    int  brickDestroyed(int toughness);
    int  addBonus(int basePoints);
    void breakCombo() { m_combo = 0; }
    void loseLife();

    [[nodiscard]] int  score() const { return m_score; }
    [[nodiscard]] int  lives() const { return m_lives; }
    [[nodiscard]] int  combo() const { return m_combo; }
    [[nodiscard]] int  multiplier() const;
    [[nodiscard]] bool isOutOfLives() const { return m_lives <= 0; }

private:
    int   m_score  = 0;
    int   m_lives  = 0;
    int   m_combo  = 0;
    float m_factor = 1.f;
};
} // namespace ark
