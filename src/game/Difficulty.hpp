#pragma once

namespace ark
{
enum class Difficulty
{
    Easy,
    Normal,
    Hard
};

struct DifficultyProfile
{
    const char* name;
    float       speedFactor;
    float       paddleBonus;
    float       scoreFactor;
};

inline DifficultyProfile profileFor(Difficulty difficulty)
{
    switch (difficulty)
    {
        case Difficulty::Easy: return {"EASY", 0.85f, 24.f, 0.75f};
        case Difficulty::Hard: return {"HARD", 1.18f, -16.f, 1.5f};
        case Difficulty::Normal: break;
    }
    return {"NORMAL", 1.f, 0.f, 1.f};
}
} // namespace ark
