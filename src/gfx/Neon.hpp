#pragma once

#include <SFML/Graphics.hpp>

namespace ark::neon
{
[[nodiscard]] sf::Color withAlpha(sf::Color color, float alpha); // alpha 0..1
[[nodiscard]] sf::Color mix(sf::Color a, sf::Color b, float t);

// Rounded rectangle with a vertical gradient.
void fillRoundedRect(sf::RenderTarget& target, const sf::FloatRect& rect, float radius, sf::Color top, sf::Color bottom);

// Thin outline following a rounded rectangle.
void strokeRoundedRect(sf::RenderTarget& target, const sf::FloatRect& rect, float radius, float thickness, sf::Color color);

// Soft additive halo around a rounded rectangle.
void glowRoundedRect(sf::RenderTarget& target, const sf::FloatRect& rect, float radius, float spread, sf::Color color, float intensity);

void fillCircle(sf::RenderTarget& target, sf::Vector2f center, float radius, sf::Color color);
void glowCircle(sf::RenderTarget& target, sf::Vector2f center, float radius, float spread, sf::Color color, float intensity);
void ring(sf::RenderTarget& target, sf::Vector2f center, float radius, float thickness, sf::Color color);

void fillRect(sf::RenderTarget& target, const sf::FloatRect& rect, sf::Color top, sf::Color bottom);
} // namespace ark::neon
