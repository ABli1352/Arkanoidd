#pragma once

namespace ark::config
{
inline constexpr unsigned int WindowWidth  = 800;
inline constexpr unsigned int WindowHeight = 600;
inline constexpr const char*  WindowTitle  = "Neon Arkanoid";

inline constexpr float Width  = static_cast<float>(WindowWidth);
inline constexpr float Height = static_cast<float>(WindowHeight);
inline constexpr float Pi     = 3.14159265358979f;

// Fixed simulation step: physics behaves the same on any monitor refresh rate.
inline constexpr float FixedStep    = 1.f / 120.f;
inline constexpr float MaxFrameTime = 0.1f;

// Playing field
inline constexpr float WallLeft  = 16.f;
inline constexpr float WallRight = 784.f;
inline constexpr float WallTop   = 64.f;

// Paddle
inline constexpr float PaddleY            = 555.f;
inline constexpr float PaddleHeight       = 14.f;
inline constexpr float PaddleSpeed        = 740.f;
inline constexpr float PaddleAcceleration = 8000.f;

// Ball
inline constexpr float BallRadius       = 7.f;
inline constexpr float MaxBallSpeed     = 660.f;
inline constexpr float MaxBounceAngle   = 62.f * Pi / 180.f;
inline constexpr float MinVerticalRatio = 0.28f;
inline constexpr float StallTimeout     = 12.f;

// Brick grid
inline constexpr int   BrickColumns = 10;
inline constexpr float BrickWidth   = 70.f;
inline constexpr float BrickHeight  = 22.f;
inline constexpr float BrickGap     = 5.f;
inline constexpr float BrickTop     = 98.f;

inline constexpr int StartingLives = 3;
} // namespace ark::config
