#pragma once

#include <SFML/System/Vector2.hpp>

#include <algorithm>
#include <cmath>

namespace ark::math
{
inline float length(sf::Vector2f v)
{
    return std::sqrt(v.x * v.x + v.y * v.y);
}

inline float dot(sf::Vector2f a, sf::Vector2f b)
{
    return a.x * b.x + a.y * b.y;
}

inline sf::Vector2f normalized(sf::Vector2f v)
{
    const float len = length(v);
    return len > 0.00001f ? sf::Vector2f{v.x / len, v.y / len} : sf::Vector2f{0.f, -1.f};
}

inline sf::Vector2f reflect(sf::Vector2f velocity, sf::Vector2f normal)
{
    const float d = 2.f * dot(velocity, normal);
    return {velocity.x - d * normal.x, velocity.y - d * normal.y};
}

inline sf::Vector2f fromAngle(float radians, float magnitude)
{
    return {std::cos(radians) * magnitude, std::sin(radians) * magnitude};
}

inline float lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

inline sf::Vector2f lerp(sf::Vector2f a, sf::Vector2f b, float t)
{
    return {lerp(a.x, b.x, t), lerp(a.y, b.y, t)};
}

// Frame-rate independent smoothing towards a target.
inline float approach(float current, float target, float rate, float dt)
{
    return lerp(current, target, 1.f - std::exp(-rate * dt));
}

inline float easeOutCubic(float t)
{
    const float u = 1.f - std::clamp(t, 0.f, 1.f);
    return 1.f - u * u * u;
}
} // namespace ark::math
