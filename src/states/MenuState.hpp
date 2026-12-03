#pragma once

#include "states/State.hpp"
#include "ui/Menu.hpp"

namespace ark
{
class MenuState : public State
{
public:
    explicit MenuState(Game& game);

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderTarget& target, float alpha) override;

private:
    Menu  m_menu;
    float m_time = 0.f;
};
} // namespace ark
