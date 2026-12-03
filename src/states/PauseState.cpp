#include "states/PauseState.hpp"

#include "core/Config.hpp"
#include "core/Game.hpp"
#include "gfx/Neon.hpp"
#include "states/MenuState.hpp"
#include "states/PlayState.hpp"
#include "states/SettingsState.hpp"

#include <memory>
#include <string>

namespace ark
{
PauseState::PauseState(Game& game, PlayState& play) : State(game), m_menu(game.audio())
{
    const auto bounds = [](float y) { return sf::FloatRect{{270.f, y}, {260.f, 48.f}}; };

    m_menu.add({bounds(240.f), {0, 230, 255}, [] { return std::string("RESUME"); }, [this] { m_game.pop(); }});
    m_menu.add({bounds(303.f), {40, 255, 165}, [] { return std::string("RESTART"); }, [this, &play]
                {
                    play.restart();
                    m_game.pop();
                }});
    m_menu.add({bounds(366.f), {180, 90, 255}, [] { return std::string("SETTINGS"); }, [this]
                { m_game.push(std::make_unique<SettingsState>(m_game)); }});
    m_menu.add({bounds(429.f), {255, 55, 150}, [] { return std::string("MAIN MENU"); }, [this]
                { m_game.replaceAll(std::make_unique<MenuState>(m_game)); }});

    game.audio().stopAll();
}

void PauseState::handleEvent(const sf::Event& event)
{
    if (const auto* key = event.getIf<sf::Event::KeyPressed>())
    {
        if (key->code == sf::Keyboard::Key::Escape || key->scancode == sf::Keyboard::Scan::P)
        {
            m_game.pop();
            return;
        }
    }
    m_menu.handleEvent(event, m_game.window(), m_game.view());
}

void PauseState::update(float dt)
{
    m_menu.update(dt);
}

void PauseState::render(sf::RenderTarget& target, float)
{
    const sf::Color shade{5, 5, 16, 205};
    neon::fillRect(target, {{0.f, 0.f}, {config::Width, config::Height}}, shade, shade);
    m_game.font().draw(target, "PAUSE", {400.f, 165.f}, {52.f, {90, 235, 255}, 0.45f});
    m_menu.draw(target, m_game.font());
}
} // namespace ark
