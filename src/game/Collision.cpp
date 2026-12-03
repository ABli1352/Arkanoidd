#include "game/Collision.hpp"

#include "core/MathUtils.hpp"

#include <algorithm>

namespace ark
{
std::optional<Contact> circleVsRect(sf::Vector2f center, float radius, const sf::FloatRect& rect)
{
    const float left   = rect.position.x;
    const float top    = rect.position.y;
    const float right  = left + rect.size.x;
    const float bottom = top + rect.size.y;

    const sf::Vector2f closest{std::clamp(center.x, left, right), std::clamp(center.y, top, bottom)};
    const sf::Vector2f offset   = center - closest;
    const float        distance = math::length(offset);

    if (distance >= radius)
        return std::nullopt;

    if (distance > 0.0001f)
        return Contact{offset / distance, closest, radius - distance};

    // The centre is inside the rectangle: leave through the nearest side.
    const float toLeft   = center.x - left;
    const float toRight  = right - center.x;
    const float toTop    = center.y - top;
    const float toBottom = bottom - center.y;
    const float nearest  = std::min({toLeft, toRight, toTop, toBottom});

    if (nearest == toTop)
        return Contact{{0.f, -1.f}, {center.x, top}, radius + toTop};
    if (nearest == toBottom)
        return Contact{{0.f, 1.f}, {center.x, bottom}, radius + toBottom};
    if (nearest == toLeft)
        return Contact{{-1.f, 0.f}, {left, center.y}, radius + toLeft};
    return Contact{{1.f, 0.f}, {right, center.y}, radius + toRight};
}
} // namespace ark
