#include "states/EndState.hpp"

#include "core/Config.hpp"
#include "core/Game.hpp"
#include "core/MathUtils.hpp"
#include "gfx/Neon.hpp"
#include "states/MenuState.hpp"
#include "states/PlayState.hpp"

#include <algorithm>
#include <cmath>
#include <memory>
#include <string>

namespace ark
{
EndState::EndState(Game& game, PlayState& play, bool victory, int score, int level, bool newRecord) :
State(game),
m_play(play),
m_menu(game.audio()),
m_victory(victory),
m_newRecord(newRecord),
m_score(score),
m_level(level)
{
    const auto bounds = [](float y) { return sf::FloatRect{{270.f, y}, {260.f, 48.f}}; };

    m_menu.add({bounds(390.f), {0, 230, 255}, [] { return std::string("PLAY AGAIN"); }, [this] { restart(); }});
    m_menu.add({bounds(455.f), {255, 55, 150}, [] { return std::string("MAIN MENU"); }, [this]
                { m_game.replaceAll(std::make_unique<MenuState>(m_game)); }});
}

void EndState::restart()
{
    m_play.restart();
    m_game.pop();
}

void EndState::handleEvent(const sf::Event& event)
{
    // A short delay protects against accidentally skipping the screen while still playing.
    if (m_time < 0.6f)
        return;

    if (const auto* key = event.getIf<sf::Event::KeyPressed>())
    {
        if (key->scancode == sf::Keyboard::Scan::R)
        {
            restart();
            return;
        }
        if (key->code == sf::Keyboard::Key::Escape)
        {
            m_game.replaceAll(std::make_unique<MenuState>(m_game));
            return;
        }
    }
    m_menu.handleEvent(event, m_game.window(), m_game.view());
}

void EndState::update(float dt)
{
    m_time += dt;
    m_menu.update(dt);
    m_play.updateEffects(dt);
    m_fireworks.update(dt);

    if (!m_victory || !m_game.settings().particles)
        return;

    m_fireworkTimer -= dt;
    if (m_fireworkTimer > 0.f)
        return;

    static const sf::Color colors[] = {{0, 230, 255}, {255, 65, 190}, {250, 235, 80}, {40, 255, 165}};
    const int              i        = m_fireworkIndex++;
    const sf::Vector2f     p{80.f + static_cast<float>((i * 277) % 640), 80.f + static_cast<float>((i * 131) % 260)};
    m_fireworks.sparks(p, colors[i % 4], 60, 300.f);
    m_fireworks.shockwave(p, colors[i % 4], 70.f);
    m_fireworkTimer = 0.42f;
}

void EndState::render(sf::RenderTarget& target, float)
{
    const float     fade = std::min(1.f, m_time / 0.5f);
    const sf::Color shade{5, 5, 16, static_cast<std::uint8_t>(215.f * fade)};
    neon::fillRect(target, {{0.f, 0.f}, {config::Width, config::Height}}, shade, shade);
    m_fireworks.draw(target, m_game.font());

    const VectorFont& font  = m_game.font();
    const sf::Color   color = m_victory ? sf::Color(250, 235, 80) : sf::Color(255, 60, 100);
    const float       drop  = (1.f - math::easeOutCubic(m_time / 0.7f)) * 80.f;

    font.draw(target, m_victory ? "VICTORY!" : "GAME OVER", {400.f, 150.f - drop}, {60.f, color, 0.5f, Align::Center, 0.11f});
    font.draw(target, m_victory ? "ALL LEVELS COMPLETED" : "YOU REACHED LEVEL " + std::to_string(m_level),
              {400.f, 215.f}, {14.f, sf::Color::White, 0.2f});
    font.draw(target, "SCORE", {400.f, 258.f}, {12.f, {140, 155, 205}, 0.1f});

    const int shown = static_cast<int>(std::lround(static_cast<float>(m_score) * math::easeOutCubic(m_time / 1.2f)));
    font.draw(target, std::to_string(shown), {400.f, 298.f}, {40.f, {90, 235, 255}, 0.45f});

    if (m_newRecord)
        font.draw(target, "NEW BEST SCORE!", {400.f, 348.f}, {14.f + std::sin(m_time * 6.f), {40, 255, 165}, 0.4f});
    else
        font.draw(target, "BEST " + std::to_string(m_game.bestScore()), {400.f, 348.f}, {13.f, {190, 190, 220}, 0.15f});

    m_menu.draw(target, font);
    font.draw(target, "R - RESTART    ESC - MENU", {400.f, 528.f}, {10.f, {130, 145, 190}, 0.1f});
}
} // namespace ark
