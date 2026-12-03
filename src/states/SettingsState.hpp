#pragma once

#include "states/State.hpp"
#include "ui/Menu.hpp"

namespace ark
{
class SettingsState : public State
{
public:
    explicit SettingsState(Game& game);

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderTarget& target, float alpha) override;

private:
    Menu m_menu;
};
} // namespace ark
