#pragma once

#include "game/Difficulty.hpp"

namespace ark
{
struct Settings
{
    int        soundVolume = 70; // 0..100
    Difficulty difficulty  = Difficulty::Normal;
    bool       screenShake = true;
    bool       particles   = true;
    bool       ballTrail   = true;
};
} // namespace ark
