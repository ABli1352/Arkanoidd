#pragma once

#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>

#include <optional>

namespace ark
{
struct Contact
{
    sf::Vector2f normal; // points from the rectangle towards the circle
    sf::Vector2f point;  // contact point on the rectangle
    float        depth;  // penetration depth
};

[[nodiscard]] std::optional<Contact> circleVsRect(sf::Vector2f center, float radius, const sf::FloatRect& rect);
} // namespace ark
