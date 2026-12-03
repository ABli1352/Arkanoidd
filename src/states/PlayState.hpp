#pragma once

#include "game/World.hpp"
#include "gfx/Effects.hpp"
#include "states/State.hpp"

namespace ark
{
// Runs a game session: input, simulation, effects and the in-game picture.
class PlayState : public State
{
public:
    explicit PlayState(Game& game);

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderTarget& target, float alpha) override;

    void restart();

    // Visuals keep fading while an end screen is shown on top.
    void updateEffects(float dt);

private:
    void pause();
    void processEvents();
    void startLevelIntro();
    [[nodiscard]] int readDirection() const;

    void drawBricks(sf::RenderTarget& target) const;
    void drawPaddle(sf::RenderTarget& target, float alpha) const;
    void drawBall(sf::RenderTarget& target, float alpha) const;
    void drawHud(sf::RenderTarget& target) const;
    void drawMessages(sf::RenderTarget& target) const;

    World   m_world;
    Effects m_effects;
    float   m_time           = 0.f;
    float   m_introTimer     = 0.f;
    float   m_clearTimer     = 0.f;
    float   m_endTimer       = 0.f;
    float   m_paddleGlow     = 0.f;
    float   m_displayedScore = 0.f;
};
} // namespace ark
