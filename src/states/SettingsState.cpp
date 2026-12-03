#include "states/SettingsState.hpp"

#include "core/Game.hpp"
#include "game/Difficulty.hpp"

#include <algorithm>
#include <string>

namespace ark
{
namespace
{
std::string onOff(bool value)
{
    return value ? "ON" : "OFF";
}
} // namespace

SettingsState::SettingsState(Game& game) : State(game), m_menu(game.audio())
{
    const auto bounds = [](float y) { return sf::FloatRect{{210.f, y}, {380.f, 46.f}}; };

    const auto changeVolume = [this](int direction)
    {
        Settings& s   = m_game.settings();
        s.soundVolume = std::clamp(s.soundVolume + direction * 10, 0, 100);
        m_game.audio().setVolume(s.soundVolume);
    };
    const auto changeDifficulty = [this](int direction)
    {
        Settings& s     = m_game.settings();
        const int value = (static_cast<int>(s.difficulty) + direction + 3) % 3;
        s.difficulty    = static_cast<Difficulty>(value);
    };

    m_menu.add({bounds(150.f), {0, 230, 255},
                [this] { return "SOUND: " + std::to_string(m_game.settings().soundVolume) + "%"; },
                {}, changeVolume});
    m_menu.add({bounds(212.f), {250, 200, 50},
                [this] { return std::string("DIFFICULTY: ") + profileFor(m_game.settings().difficulty).name; },
                {}, changeDifficulty});
    m_menu.add({bounds(274.f), {40, 255, 165},
                [this] { return "SCREEN SHAKE: " + onOff(m_game.settings().screenShake); },
                {}, [this](int) { m_game.settings().screenShake = !m_game.settings().screenShake; }});
    m_menu.add({bounds(336.f), {80, 140, 255},
                [this] { return "PARTICLES: " + onOff(m_game.settings().particles); },
                {}, [this](int) { m_game.settings().particles = !m_game.settings().particles; }});
    m_menu.add({bounds(398.f), {180, 90, 255},
                [this] { return "BALL TRAIL: " + onOff(m_game.settings().ballTrail); },
                {}, [this](int) { m_game.settings().ballTrail = !m_game.settings().ballTrail; }});
    m_menu.add({bounds(478.f), {255, 55, 150}, [] { return std::string("BACK"); }, [this] { m_game.pop(); }});
}

void SettingsState::handleEvent(const sf::Event& event)
{
    if (const auto* key = event.getIf<sf::Event::KeyPressed>())
    {
        if (key->code == sf::Keyboard::Key::Escape || key->scancode == sf::Keyboard::Scan::Backspace)
        {
            m_game.pop();
            return;
        }
    }
    m_menu.handleEvent(event, m_game.window(), m_game.view());
}

void SettingsState::update(float dt)
{
    m_menu.update(dt);
}

void SettingsState::render(sf::RenderTarget& target, float)
{
    m_game.background().draw(target, {180, 90, 255});
    const VectorFont& font = m_game.font();

    font.draw(target, "SETTINGS", {400.f, 85.f}, {44.f, {200, 130, 255}, 0.4f});
    m_menu.draw(target, font);
    font.draw(target, "UP / DOWN - SELECT    LEFT / RIGHT - CHANGE    ESC - BACK", {400.f, 555.f}, {10.f, {130, 145, 190}, 0.1f});
    font.draw(target, "DIFFICULTY APPLIES TO THE NEXT GAME", {400.f, 578.f}, {9.f, {105, 115, 155}, 0.f});
}
} // namespace ark
