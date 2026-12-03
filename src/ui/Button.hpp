#pragma once

#include "gfx/VectorFont.hpp"

#include <SFML/Graphics.hpp>

#include <functional>
#include <string>

namespace ark
{
class Button
{
public:
    using Label  = std::function<std::string()>;
    using Action = std::function<void()>;
    using Adjust = std::function<void(int)>; // -1 or +1, for option rows

    Button(sf::FloatRect bounds, sf::Color color, Label label, Action action, Adjust adjust = {});

    void update(float dt, bool selected);
    void draw(sf::RenderTarget& target, const VectorFont& font) const;

    void activate() const;
    void adjust(int direction) const;

    [[nodiscard]] bool contains(sf::Vector2f point) const { return m_bounds.contains(point); }
    [[nodiscard]] bool isAdjustable() const { return static_cast<bool>(m_adjust); }
    [[nodiscard]] const sf::FloatRect& bounds() const { return m_bounds; }

private:
    sf::FloatRect m_bounds;
    sf::Color     m_color;
    Label         m_label;
    Action        m_action;
    Adjust        m_adjust;
    float         m_highlight = 0.f;
};
} // namespace ark
