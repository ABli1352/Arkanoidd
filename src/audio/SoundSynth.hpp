#pragma once

#include <cstdint>
#include <vector>

namespace ark
{
enum class SoundId
{
    Launch,
    Wall,
    Paddle,
    BrickHit,
    BrickBreak,
    Steel,
    LifeLost,
    LevelClear,
    Victory,
    GameOver,
    MenuMove,
    MenuSelect,
    Count
};

inline constexpr unsigned int SampleRate = 44100;

// Generates every sound effect mathematically, so no audio files are needed.
class SoundSynth
{
public:
    [[nodiscard]] static std::vector<std::int16_t> generate(SoundId id);
};
} // namespace ark
