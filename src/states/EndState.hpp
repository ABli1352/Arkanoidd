#pragma once

#include "gfx/Effects.hpp"
#include "states/State.hpp"
#include "ui/Menu.hpp"

namespace ark
{
class PlayState;

// Victory and defeat screen.
class EndState : public State
{
public:
    EndState(Game& game, PlayState& play, bool victory, int score, int level, bool newRecord);

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderTarget& target, float alpha) override;
    [[nodiscard]] bool isOverlay() const override { return true; }

private:
    void restart();

    PlayState& m_play;
    Menu       m_menu;
    Effects    m_fireworks;
    bool       m_victory;
    bool       m_newRecord;
    int        m_score;
    int        m_level;
    float      m_time          = 0.f;
    float      m_fireworkTimer = 0.f;
    int        m_fireworkIndex = 0;
};
} // namespace ark
