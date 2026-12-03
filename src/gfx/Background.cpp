#include "gfx/Background.hpp"

#include "core/Config.hpp"
#include "gfx/Neon.hpp"

#include <cmath>
#include <random>

namespace ark
{
Background::Background()
{
    std::mt19937                          random(7u);
    std::uniform_real_distribution<float> unit(0.f, 1.f);
    for (int i = 0; i < 90; ++i)
    {
        m_stars.push_back({{unit(random) * config::Width, unit(random) * config::Height},
                           0.6f + unit(random) * 1.3f,
                           4.f + unit(random) * 16.f,
                           unit(random) * 6.28f});
    }
}

void Background::draw(sf::RenderTarget& target, sf::Color accent) const
{
    neon::fillRect(target, {{-20.f, -20.f}, {config::Width + 40.f, config::Height + 40.f}}, {7, 8, 22}, {19, 8, 36});

    for (const Star& star : m_stars)
    {
        const float y       = std::fmod(star.position.y + m_time * star.speed, config::Height);
        const float twinkle = 0.35f + 0.3f * std::sin(m_time * 2.f + star.phase);
        neon::fillRect(target,
                       {{star.position.x, y}, {star.radius, star.radius}},
                       neon::withAlpha({170, 200, 255}, twinkle),
                       neon::withAlpha({170, 200, 255}, twinkle));
    }

    constexpr float horizon = 400.f;
    const sf::Color clear   = neon::withAlpha(accent, 0.f);

    // Horizontal lines move towards the viewer.
    for (int i = 0; i < 12; ++i)
    {
        const float depth = std::fmod(static_cast<float>(i) / 12.f + m_time * 0.06f, 1.f);
        const float y     = horizon + depth * depth * (config::Height - horizon);
        const auto  color = neon::withAlpha(accent, 0.18f * depth);
        neon::fillRect(target, {{0.f, y}, {config::Width, 1.f}}, color, color);
    }

    // Vertical lines converge at the horizon.
    std::vector<sf::Vertex> lines;
    for (int i = -12; i <= 12; ++i)
    {
        lines.push_back({{config::Width / 2.f + static_cast<float>(i) * 16.f, horizon}, clear});
        lines.push_back({{config::Width / 2.f + static_cast<float>(i) * 90.f, config::Height}, neon::withAlpha(accent, 0.16f)});
    }
    target.draw(lines.data(), lines.size(), sf::PrimitiveType::Lines);

    neon::glowCircle(target, {110.f, 120.f}, 10.f, 260.f, accent, 0.035f);
    neon::glowCircle(target, {700.f, 430.f}, 10.f, 300.f, {255, 40, 170}, 0.035f);
}
} // namespace ark
