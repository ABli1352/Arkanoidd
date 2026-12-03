#include "states/MenuState.hpp"

#include "core/Config.hpp"
#include "core/Game.hpp"
#include "gfx/Neon.hpp"
#include "states/PlayState.hpp"
#include "states/SettingsState.hpp"

#include <cmath>
#include <memory>
#include <string>

namespace ark
{
MenuState::MenuState(Game& game) : State(game), m_menu(game.audio())
{
    const auto bounds = [](float y) { return sf::FloatRect{{270.f, y}, {260.f, 50.f}}; };

    m_menu.add({bounds(285.f), {0, 230, 255}, [] { return std::string("PLAY"); }, [this]
                { m_game.replaceAll(std::make_unique<PlayState>(m_game)); }});
    m_menu.add({bounds(355.f), {180, 90, 255}, [] { return std::string("SETTINGS"); }, [this]
                { m_game.push(std::make_unique<SettingsState>(m_game)); }});
    m_menu.add({bounds(425.f), {255, 55, 150}, [] { return std::string("EXIT"); }, [this] { m_game.quit(); }});
}

void MenuState::handleEvent(const sf::Event& event)
{
    m_menu.handleEvent(event, m_game.window(), m_game.view());
}

void MenuState::update(float dt)
{
    m_time += dt;
    m_menu.update(dt);
}

void MenuState::render(sf::RenderTarget& target, float)
{
    m_game.background().draw(target, {0, 200, 255});
    const VectorFont& font = m_game.font();

    // Decorative bricks above the title.
    for (int i = 0; i < 10; ++i)
    {
        const float         bob = std::sin(m_time * 2.2f + static_cast<float>(i) * 0.55f) * 6.f;
        const sf::FloatRect rect{{93.f + static_cast<float>(i) * 62.f, 52.f + bob}, {54.f, 16.f}};
        const sf::Color     color = Brick({}, 1, i, 0).color();
        neon::glowRoundedRect(target, rect, 5.f, 12.f, color, 0.3f);
        neon::fillRoundedRect(target, rect, 5.f, neon::mix(color, sf::Color::White, 0.35f), color);
    }

    const float pulse = 0.35f + 0.12f * std::sin(m_time * 2.5f);
    font.draw(target, "NEON", {400.f, 125.f}, {42.f, {255, 70, 200}, pulse, Align::Center, 0.11f});
    font.draw(target, "ARKANOID", {400.f, 195.f}, {64.f, {90, 235, 255}, pulse, Align::Center, 0.11f});

    m_menu.draw(target, font);

    if (m_game.bestScore() > 0)
        font.draw(target, "BEST SCORE  " + std::to_string(m_game.bestScore()), {400.f, 510.f}, {15.f, {250, 235, 90}});

    font.draw(target, "A / D OR ARROWS - MOVE    SPACE - LAUNCH    P / ESC - PAUSE", {400.f, 565.f}, {10.f, {130, 145, 190}, 0.1f});
}
} // namespace ark
