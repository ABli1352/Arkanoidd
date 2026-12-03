#pragma once

#include "audio/AudioManager.hpp"
#include "core/Settings.hpp"
#include "gfx/Background.hpp"
#include "gfx/VectorFont.hpp"
#include "states/State.hpp"

#include <SFML/Graphics.hpp>

#include <memory>
#include <vector>

namespace ark
{
// Owns the window, shared services and the state stack; runs the main loop.
class Game
{
public:
    Game();

    void run();

    // State changes are queued and applied between updates, so a state can safely remove itself.
    void push(std::unique_ptr<State> state);
    void pop();
    void replaceAll(std::unique_ptr<State> state);
    void quit();

    // Returns true when the score is a new best.
    bool submitScore(int score);

    [[nodiscard]] sf::RenderWindow& window() { return m_window; }
    [[nodiscard]] const sf::View&   view() const { return m_view; }
    [[nodiscard]] AudioManager&     audio() { return m_audio; }
    [[nodiscard]] Settings&         settings() { return m_settings; }
    [[nodiscard]] const VectorFont& font() const { return m_font; }
    [[nodiscard]] const Background& background() const { return m_background; }
    [[nodiscard]] int               bestScore() const { return m_bestScore; }

private:
    enum class Action
    {
        Push,
        Pop,
        ReplaceAll
    };

    struct Change
    {
        Action                 action;
        std::unique_ptr<State> state;
    };

    void processEvents();
    void update(float dt);
    void render(float alpha);
    void applyChanges();
    void updateView(sf::Vector2u windowSize);

    sf::RenderWindow                    m_window;
    sf::View                            m_view;
    Settings                            m_settings;
    AudioManager                        m_audio;
    VectorFont                          m_font;
    Background                          m_background;
    std::vector<std::unique_ptr<State>> m_states;
    std::vector<Change>                 m_changes;
    int                                 m_bestScore = 0;
};
} // namespace ark
