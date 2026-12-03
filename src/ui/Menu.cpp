#include "ui/Menu.hpp"

#include "audio/AudioManager.hpp"

namespace ark
{
void Menu::select(std::size_t index)
{
    if (index == m_selected)
        return;
    m_selected = index;
    m_audio.play(SoundId::MenuMove);
}

void Menu::activateSelected()
{
    m_audio.play(SoundId::MenuSelect);
    m_buttons[m_selected].activate();
}

void Menu::adjustSelected(int direction)
{
    if (!m_buttons[m_selected].isAdjustable())
        return;
    m_buttons[m_selected].adjust(direction);
    m_audio.play(SoundId::MenuSelect);
}

void Menu::handleEvent(const sf::Event& event, const sf::RenderWindow& window, const sf::View& view)
{
    if (m_buttons.empty())
        return;

    if (const auto* key = event.getIf<sf::Event::KeyPressed>())
    {
        // Scancodes refer to physical keys, so W/A/S/D work with any keyboard layout.
        using Scan      = sf::Keyboard::Scan;
        const auto code = key->scancode;

        if (code == Scan::Up || code == Scan::W)
            select((m_selected + m_buttons.size() - 1) % m_buttons.size());
        else if (code == Scan::Down || code == Scan::S || code == Scan::Tab)
            select((m_selected + 1) % m_buttons.size());
        else if (code == Scan::Left || code == Scan::A)
            adjustSelected(-1);
        else if (code == Scan::Right || code == Scan::D)
            adjustSelected(1);
        else if (code == Scan::Enter || code == Scan::NumpadEnter || code == Scan::Space)
            activateSelected();
    }
    else if (const auto* moved = event.getIf<sf::Event::MouseMoved>())
    {
        const sf::Vector2f point = window.mapPixelToCoords(moved->position, view);
        for (std::size_t i = 0; i < m_buttons.size(); ++i)
            if (m_buttons[i].contains(point))
                select(i);
    }
    else if (const auto* pressed = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (pressed->button != sf::Mouse::Button::Left)
            return;
        const sf::Vector2f point = window.mapPixelToCoords(pressed->position, view);
        for (std::size_t i = 0; i < m_buttons.size(); ++i)
        {
            const Button& button = m_buttons[i];
            if (!button.contains(point))
                continue;
            m_selected = i;
            if (button.isAdjustable())
                adjustSelected(point.x < button.bounds().position.x + button.bounds().size.x / 2.f ? -1 : 1);
            else
                activateSelected();
            return;
        }
    }
}

void Menu::update(float dt)
{
    for (std::size_t i = 0; i < m_buttons.size(); ++i)
        m_buttons[i].update(dt, i == m_selected);
}

void Menu::draw(sf::RenderTarget& target, const VectorFont& font) const
{
    for (const Button& button : m_buttons)
        button.draw(target, font);
}
} // namespace ark
