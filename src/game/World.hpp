#pragma once

#include "game/Ball.hpp"
#include "game/Brick.hpp"
#include "game/Difficulty.hpp"
#include "game/GameEvent.hpp"
#include "game/Paddle.hpp"
#include "game/ScoreKeeper.hpp"

#include <cstdint>
#include <random>
#include <vector>

namespace ark
{
// Pure game rules and physics. Knows nothing about windows, drawing or audio.
class World
{
public:
    enum class Phase
    {
        Serving,      // ball sits on the paddle
        Playing,      // ball in flight
        LevelCleared, // waiting for advanceLevel()
        Victory,
        GameOver
    };

    explicit World(std::uint32_t seed);

    void startGame(Difficulty difficulty);
    void loadLevel(int index);
    void advanceLevel();
    void launch();
    void update(float dt, int paddleDirection);

    [[nodiscard]] std::vector<GameEvent> takeEvents();

    [[nodiscard]] Phase                     phase() const { return m_phase; }
    [[nodiscard]] const Paddle&             paddle() const { return m_paddle; }
    [[nodiscard]] const Ball&               ball() const { return m_ball; }
    [[nodiscard]] const std::vector<Brick>& bricks() const { return m_bricks; }
    [[nodiscard]] const ScoreKeeper&        score() const { return m_score; }
    [[nodiscard]] int                       levelIndex() const { return m_level; }
    [[nodiscard]] Difficulty                difficulty() const { return m_difficulty; }
    [[nodiscard]] int                       remainingBricks() const;

private:
    void attachBall();
    void simulateBall(float dt);
    void collideWalls();
    void collidePaddle();
    void collideBricks();
    void breakStall(float dt);
    void loseBall();
    void finishLevel();
    void emit(GameEvent::Type type, sf::Vector2f position, sf::Color color = sf::Color::White, int points = 0);
    [[nodiscard]] float baseSpeed() const;
    [[nodiscard]] float randomRange(float low, float high);

    std::mt19937           m_random;
    Paddle                 m_paddle;
    Ball                   m_ball;
    std::vector<Brick>     m_bricks;
    ScoreKeeper            m_score;
    std::vector<GameEvent> m_events;
    Phase                  m_phase       = Phase::Serving;
    Difficulty             m_difficulty  = Difficulty::Normal;
    int                    m_level       = 0;
    float                  m_targetSpeed = 0.f;
    float                  m_stallTimer  = 0.f;
};
} // namespace ark
