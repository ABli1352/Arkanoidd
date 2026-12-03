#include "ui/Button.hpp"

#include "core/MathUtils.hpp"
#include "gfx/Neon.hpp"

#include <utility>

namespace ark
{
Button::Button(sf::FloatRect bounds, sf::Color color, Label label, Action action, Adjust adjust) :
m_bounds(bounds),
m_color(color),
m_label(std::move(label)),
m_action(std::move(action)),
m_adjust(std::move(adjust))
{
}

void Button::update(float dt, bool selected)
{
    m_highlight = math::approach(m_highlight, selected ? 1.f : 0.f, 14.f, dt);
}

void Button::draw(sf::RenderTarget& target, const VectorFont& font) const
{
    const float         grow = 6.f * m_highlight;
    const sf::FloatRect rect{{m_bounds.position.x - grow, m_bounds.position.y - grow * 0.3f},
                             {m_bounds.size.x + grow * 2.f, m_bounds.size.y + grow * 0.6f}};
    const float         radius = rect.size.y / 2.f;

    neon::glowRoundedRect(target, rect, radius, 10.f + 10.f * m_highlight, m_color, 0.12f + 0.3f * m_highlight);
    neon::fillRoundedRect(target,
                          rect,
                          radius,
                          neon::mix({24, 24, 52, 235}, neon::withAlpha(m_color, 0.55f), m_highlight),
                          neon::mix({12, 12, 30, 235}, neon::withAlpha(m_color, 0.2f), m_highlight));
    neon::strokeRoundedRect(target, rect, radius, 2.f, neon::mix(m_color, sf::Color::White, 0.5f * m_highlight));

    TextStyle style;
    style.size  = 19.f;
    style.color = neon::mix({200, 210, 240}, sf::Color::White, m_highlight);
    style.glow  = 0.15f + 0.3f * m_highlight;

    const sf::Vector2f center = m_bounds.position + m_bounds.size / 2.f;
    font.draw(target, m_label(), center, style);

    if (isAdjustable())
    {
        style.color = m_color;
        font.draw(target, "<", {rect.position.x + 24.f, center.y}, style);
        font.draw(target, ">", {rect.position.x + rect.size.x - 24.f, center.y}, style);
    }
}

void Button::activate() const
{
    if (m_action)
        m_action();
}

void Button::adjust(int direction) const
{
    if (m_adjust)
        m_adjust(direction);
}
} // namespace ark
