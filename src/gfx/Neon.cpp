#include "gfx/Neon.hpp"

#include "core/Config.hpp"
#include "core/MathUtils.hpp"

#include <algorithm>
#include <cmath>
#include <vector>

namespace ark::neon
{
namespace
{
constexpr int CornerSegments = 8;
constexpr int CircleSegments = 40;

struct OutlinePoint
{
    sf::Vector2f position;
    sf::Vector2f normal;
};

std::vector<OutlinePoint> roundedOutline(const sf::FloatRect& rect, float radius)
{
    radius = std::max(0.f, std::min({radius, rect.size.x / 2.f, rect.size.y / 2.f}));

    const float left   = rect.position.x + radius;
    const float top    = rect.position.y + radius;
    const float right  = rect.position.x + rect.size.x - radius;
    const float bottom = rect.position.y + rect.size.y - radius;

    const sf::Vector2f corners[4] = {{right, bottom}, {left, bottom}, {left, top}, {right, top}};

    std::vector<OutlinePoint> points;
    points.reserve(4 * (CornerSegments + 1));
    for (int corner = 0; corner < 4; ++corner)
    {
        for (int i = 0; i <= CornerSegments; ++i)
        {
            const float angle = (static_cast<float>(corner) + static_cast<float>(i) / CornerSegments) * config::Pi / 2.f;
            const sf::Vector2f normal{std::cos(angle), std::sin(angle)};
            points.push_back({corners[corner] + normal * radius, normal});
        }
    }
    return points;
}

std::vector<OutlinePoint> circleOutline(sf::Vector2f center, float radius)
{
    std::vector<OutlinePoint> points;
    points.reserve(CircleSegments);
    for (int i = 0; i < CircleSegments; ++i)
    {
        const float        angle = static_cast<float>(i) / CircleSegments * 2.f * config::Pi;
        const sf::Vector2f normal{std::cos(angle), std::sin(angle)};
        points.push_back({center + normal * radius, normal});
    }
    return points;
}

// Builds a closed band between two offsets from an outline.
void drawBand(sf::RenderTarget&                target,
              const std::vector<OutlinePoint>& outline,
              float                            innerOffset,
              float                            outerOffset,
              sf::Color                        inner,
              sf::Color                        outer,
              const sf::RenderStates&          states)
{
    std::vector<sf::Vertex> vertices;
    vertices.reserve(outline.size() * 6);
    for (std::size_t i = 0; i < outline.size(); ++i)
    {
        const OutlinePoint& a = outline[i];
        const OutlinePoint& b = outline[(i + 1) % outline.size()];

        const sf::Vector2f a0 = a.position + a.normal * innerOffset;
        const sf::Vector2f a1 = a.position + a.normal * outerOffset;
        const sf::Vector2f b0 = b.position + b.normal * innerOffset;
        const sf::Vector2f b1 = b.position + b.normal * outerOffset;

        vertices.push_back({a0, inner});
        vertices.push_back({a1, outer});
        vertices.push_back({b1, outer});
        vertices.push_back({a0, inner});
        vertices.push_back({b1, outer});
        vertices.push_back({b0, inner});
    }
    target.draw(vertices.data(), vertices.size(), sf::PrimitiveType::Triangles, states);
}
} // namespace

sf::Color withAlpha(sf::Color color, float alpha)
{
    color.a = static_cast<std::uint8_t>(std::clamp(alpha, 0.f, 1.f) * 255.f);
    return color;
}

sf::Color mix(sf::Color a, sf::Color b, float t)
{
    t                  = std::clamp(t, 0.f, 1.f);
    const auto channel = [t](std::uint8_t x, std::uint8_t y)
    { return static_cast<std::uint8_t>(math::lerp(static_cast<float>(x), static_cast<float>(y), t)); };
    return {channel(a.r, b.r), channel(a.g, b.g), channel(a.b, b.b), channel(a.a, b.a)};
}

void fillRoundedRect(sf::RenderTarget& target, const sf::FloatRect& rect, float radius, sf::Color top, sf::Color bottom)
{
    const auto  outline = roundedOutline(rect, radius);
    const float height  = std::max(rect.size.y, 1.f);
    const auto  shade   = [&](sf::Vector2f p) { return mix(top, bottom, (p.y - rect.position.y) / height); };
    const sf::Vector2f center = rect.position + rect.size / 2.f;

    std::vector<sf::Vertex> vertices;
    vertices.reserve(outline.size() * 3);
    for (std::size_t i = 0; i < outline.size(); ++i)
    {
        const sf::Vector2f a = outline[i].position;
        const sf::Vector2f b = outline[(i + 1) % outline.size()].position;
        vertices.push_back({center, shade(center)});
        vertices.push_back({a, shade(a)});
        vertices.push_back({b, shade(b)});
    }
    target.draw(vertices.data(), vertices.size(), sf::PrimitiveType::Triangles);
}

void strokeRoundedRect(sf::RenderTarget& target, const sf::FloatRect& rect, float radius, float thickness, sf::Color color)
{
    drawBand(target, roundedOutline(rect, radius), -thickness, 0.f, color, color, sf::RenderStates::Default);
}

void glowRoundedRect(sf::RenderTarget& target, const sf::FloatRect& rect, float radius, float spread, sf::Color color, float intensity)
{
    const auto             outline = roundedOutline(rect, radius);
    const sf::RenderStates additive(sf::BlendAdd);
    drawBand(target, outline, 0.f, spread * 0.4f, withAlpha(color, intensity), withAlpha(color, intensity * 0.3f), additive);
    drawBand(target, outline, spread * 0.4f, spread, withAlpha(color, intensity * 0.3f), withAlpha(color, 0.f), additive);
}

void fillCircle(sf::RenderTarget& target, sf::Vector2f center, float radius, sf::Color color)
{
    drawBand(target, circleOutline(center, radius), -radius, 0.f, color, color, sf::RenderStates::Default);
}

void glowCircle(sf::RenderTarget& target, sf::Vector2f center, float radius, float spread, sf::Color color, float intensity)
{
    const auto             outline = circleOutline(center, radius);
    const sf::RenderStates additive(sf::BlendAdd);
    drawBand(target, outline, -radius, 0.f, withAlpha(color, intensity), withAlpha(color, intensity), additive);
    drawBand(target, outline, 0.f, spread, withAlpha(color, intensity), withAlpha(color, 0.f), additive);
}

void ring(sf::RenderTarget& target, sf::Vector2f center, float radius, float thickness, sf::Color color)
{
    const auto             outline = circleOutline(center, radius);
    const sf::RenderStates additive(sf::BlendAdd);
    drawBand(target, outline, -thickness, 0.f, withAlpha(color, 0.f), color, additive);
    drawBand(target, outline, 0.f, thickness, color, withAlpha(color, 0.f), additive);
}

void fillRect(sf::RenderTarget& target, const sf::FloatRect& rect, sf::Color top, sf::Color bottom)
{
    const sf::Vector2f a = rect.position;
    const sf::Vector2f b{a.x + rect.size.x, a.y};
    const sf::Vector2f c = a + rect.size;
    const sf::Vector2f d{a.x, c.y};

    const sf::Vertex vertices[6] = {{a, top}, {b, top}, {c, bottom}, {a, top}, {c, bottom}, {d, bottom}};
    target.draw(vertices, 6, sf::PrimitiveType::Triangles);
}
} // namespace ark::neon
