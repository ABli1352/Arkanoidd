#pragma once

#include "ui/Button.hpp"

#include <SFML/Window/Event.hpp>

#include <vector>

namespace ark
{
class AudioManager;

// A vertical list of buttons controlled by mouse or keyboard.
class Menu
{
public:
    explicit Menu(AudioManager& audio) : m_audio(audio) {}

    void add(Button button) { m_buttons.push_back(std::move(button)); }
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window, const sf::View& view);
    void update(float dt);
    void draw(sf::RenderTarget& target, const VectorFont& font) const;

private:
    void select(std::size_t index);
    void activateSelected();
    void adjustSelected(int direction);

    AudioManager&       m_audio;
    std::vector<Button> m_buttons;
    std::size_t         m_selected = 0;
};
} // namespace ark
