#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Window/Event.hpp>

namespace ark
{
class Game;

// One screen of the game. States live on a stack; overlays let the state below stay visible.
class State
{
public:
    explicit State(Game& game) : m_game(game) {}
    virtual ~State() = default;

    State(const State&)            = delete;
    State& operator=(const State&) = delete;

    virtual void handleEvent(const sf::Event& event)              = 0;
    virtual void update(float dt)                                 = 0;
    virtual void render(sf::RenderTarget& target, float alpha)    = 0;
    [[nodiscard]] virtual bool isOverlay() const { return false; }

protected:
    Game& m_game;
};
} // namespace ark
