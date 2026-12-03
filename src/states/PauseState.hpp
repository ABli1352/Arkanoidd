#pragma once

#include "states/State.hpp"
#include "ui/Menu.hpp"

namespace ark
{
class PlayState;

class PauseState : public State
{
public:
    PauseState(Game& game, PlayState& play);

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderTarget& target, float alpha) override;
    [[nodiscard]] bool isOverlay() const override { return true; }

private:
    Menu m_menu;
};
} // namespace ark
