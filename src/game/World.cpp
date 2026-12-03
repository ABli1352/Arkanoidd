#include "game/World.hpp"

#include "core/Config.hpp"
#include "core/MathUtils.hpp"
#include "game/Collision.hpp"
#include "game/Level.hpp"

#include <algorithm>
#include <cmath>
#include <optional>
#include <utility>

namespace ark
{
namespace
{
constexpr float SpeedPerBrick  = 3.5f; // the ball accelerates as bricks fall
constexpr float MaxSpeedFactor = 1.3f;
constexpr float MaxSubStep     = 3.f; // pixels; prevents tunnelling through objects
} // namespace

World::World(std::uint32_t seed) : m_random(seed)
{
    startGame(Difficulty::Normal);
}

void World::startGame(Difficulty difficulty)
{
    m_difficulty = difficulty;
    m_score.reset(profileFor(difficulty).scoreFactor);
    m_events.clear();
    loadLevel(0);
}

void World::loadLevel(int index)
{
    m_level  = std::clamp(index, 0, LevelLibrary::count() - 1);
    m_bricks = LevelLibrary::build(m_level);
    m_paddle.reset(LevelLibrary::get(m_level).paddleWidth + profileFor(m_difficulty).paddleBonus);
    m_score.breakCombo();
    attachBall();
}

void World::advanceLevel()
{
    if (m_phase == Phase::LevelCleared)
        loadLevel(m_level + 1);
}

float World::baseSpeed() const
{
    return LevelLibrary::get(m_level).ballSpeed * profileFor(m_difficulty).speedFactor;
}

float World::randomRange(float low, float high)
{
    return std::uniform_real_distribution<float>(low, high)(m_random);
}

void World::attachBall()
{
    m_phase       = Phase::Serving;
    m_targetSpeed = baseSpeed();
    m_stallTimer  = 0.f;
    m_ball.attach({m_paddle.center().x, config::PaddleY - config::BallRadius - 1.f});
}

void World::launch()
{
    if (m_phase != Phase::Serving)
        return;

    // The paddle's motion decides the serve direction.
    float angle = randomRange(0.12f, 0.42f) * (randomRange(0.f, 1.f) < 0.5f ? -1.f : 1.f);
    if (std::abs(m_paddle.velocity()) > 50.f)
        angle = std::copysign(std::abs(angle) + 0.15f, m_paddle.velocity());

    m_ball.launch(angle, m_targetSpeed);
    m_phase = Phase::Playing;
    emit(GameEvent::Type::Launch, m_ball.position());
}

void World::update(float dt, int paddleDirection)
{
    for (Brick& brick : m_bricks)
        brick.update(dt);

    if (m_phase == Phase::LevelCleared || m_phase == Phase::Victory || m_phase == Phase::GameOver)
    {
        m_paddle.update(dt, 0);
        m_ball.beginStep();
        return;
    }

    m_paddle.update(dt, paddleDirection);

    if (m_phase == Phase::Serving)
    {
        m_ball.beginStep();
        m_ball.setPosition({m_paddle.center().x, config::PaddleY - config::BallRadius - 1.f});
        return;
    }

    simulateBall(dt);
}

void World::simulateBall(float dt)
{
    m_ball.beginStep();

    const int   steps = std::max(1, static_cast<int>(std::ceil(m_ball.speed() * dt / MaxSubStep)));
    const float part  = dt / static_cast<float>(steps);

    for (int i = 0; i < steps && m_phase == Phase::Playing; ++i)
    {
        m_ball.move(part);
        collideWalls();
        collidePaddle();
        collideBricks();

        if (m_phase == Phase::Playing && m_ball.position().y - config::BallRadius > config::Height)
            loseBall();
    }

    if (m_phase == Phase::Playing)
        breakStall(dt);
}

void World::collideWalls()
{
    sf::Vector2f position = m_ball.position();
    sf::Vector2f velocity = m_ball.velocity();
    bool         bounced  = false;
    sf::Vector2f point    = position;

    if (position.x - config::BallRadius < config::WallLeft && velocity.x < 0.f)
    {
        position.x = config::WallLeft + config::BallRadius;
        velocity.x = -velocity.x;
        point      = {config::WallLeft, position.y};
        bounced    = true;
    }
    else if (position.x + config::BallRadius > config::WallRight && velocity.x > 0.f)
    {
        position.x = config::WallRight - config::BallRadius;
        velocity.x = -velocity.x;
        point      = {config::WallRight, position.y};
        bounced    = true;
    }

    if (position.y - config::BallRadius < config::WallTop && velocity.y < 0.f)
    {
        position.y = config::WallTop + config::BallRadius;
        velocity.y = -velocity.y;
        point      = {position.x, config::WallTop};
        bounced    = true;
    }

    if (!bounced)
        return;

    m_ball.setPosition(position);
    m_ball.setVelocity(velocity);
    m_ball.enforceMinimumVerticalSpeed();
    emit(GameEvent::Type::WallHit, point, sf::Color(0, 220, 255));
}

void World::collidePaddle()
{
    const auto contact = circleVsRect(m_ball.position(), config::BallRadius, m_paddle.bounds());
    if (!contact || m_ball.velocity().y <= 0.f)
        return;

    if (m_ball.position().y < m_paddle.center().y)
    {
        // Top hit: the further from the centre, the steeper the deflection.
        const float offset = std::clamp((m_ball.position().x - m_paddle.center().x) / (m_paddle.width() / 2.f), -1.f, 1.f);
        const float spin   = m_paddle.velocity() / config::PaddleSpeed * 0.18f;
        const float angle  = std::clamp(offset * config::MaxBounceAngle + spin + randomRange(-0.025f, 0.025f),
                                       -config::MaxBounceAngle,
                                       config::MaxBounceAngle);
        m_ball.setPosition({m_ball.position().x, config::PaddleY - config::BallRadius});
        m_ball.launch(angle, m_targetSpeed);
        m_score.breakCombo();
        m_stallTimer = 0.f;
        emit(GameEvent::Type::PaddleHit, contact->point, sf::Color(0, 255, 220));
        return;
    }

    // Side hit below the middle: knock the ball away, it keeps falling.
    const float  side     = m_ball.position().x < m_paddle.center().x ? -1.f : 1.f;
    sf::Vector2f velocity = m_ball.velocity();
    velocity.x            = side * std::max(std::abs(velocity.x), std::abs(m_paddle.velocity()) + 80.f);
    m_ball.setPosition({m_paddle.center().x + side * (m_paddle.width() / 2.f + config::BallRadius + 0.5f), m_ball.position().y});
    m_ball.setVelocity(velocity);
    m_ball.setSpeed(m_targetSpeed);
    emit(GameEvent::Type::PaddleHit, contact->point, sf::Color(0, 255, 220));
}

void World::collideBricks()
{
    // Resolve only the deepest contact per sub-step to avoid double reflections on seams.
    Brick*                 target = nullptr;
    std::optional<Contact> best;
    for (Brick& brick : m_bricks)
    {
        const auto contact = circleVsRect(m_ball.position(), config::BallRadius, brick.bounds());
        if (contact && (!best || contact->depth > best->depth))
        {
            best   = contact;
            target = &brick;
        }
    }

    if (target == nullptr)
        return;

    m_ball.setPosition(m_ball.position() + best->normal * (best->depth + 0.05f));
    if (math::dot(m_ball.velocity(), best->normal) >= 0.f)
        return;

    m_ball.setVelocity(math::reflect(m_ball.velocity(), best->normal));
    m_ball.enforceMinimumVerticalSpeed();

    const sf::Color    color     = target->color();
    const sf::Vector2f center    = target->bounds().position + target->bounds().size / 2.f;
    const int          toughness = target->maxHitPoints();

    if (target->isSteel())
    {
        target->hit();
        emit(GameEvent::Type::SteelHit, best->point, color);
        return;
    }

    if (!target->hit())
    {
        emit(GameEvent::Type::BrickHit, best->point, color, m_score.addBonus(10));
        return;
    }

    const int points = m_score.brickDestroyed(toughness);
    m_stallTimer     = 0.f;
    m_targetSpeed    = std::min({m_targetSpeed + SpeedPerBrick, baseSpeed() * MaxSpeedFactor, config::MaxBallSpeed});
    m_ball.setSpeed(m_targetSpeed);
    emit(GameEvent::Type::BrickDestroyed, center, color, points);

    m_bricks.erase(m_bricks.begin() + (target - m_bricks.data()));
    if (remainingBricks() == 0)
        finishLevel();
}

void World::breakStall(float dt)
{
    // Nudges the ball if it is trapped in a loop between steel bricks and walls.
    m_stallTimer += dt;
    if (m_stallTimer < config::StallTimeout)
        return;

    m_stallTimer             = 0.f;
    const float        turn  = randomRange(0.15f, 0.35f) * (randomRange(0.f, 1.f) < 0.5f ? -1.f : 1.f);
    const sf::Vector2f v     = m_ball.velocity();
    const float        angle = std::atan2(v.y, v.x) + turn;
    m_ball.setVelocity(math::fromAngle(angle, m_ball.speed()));
    m_ball.enforceMinimumVerticalSpeed();
}

void World::loseBall()
{
    m_score.loseLife();
    emit(GameEvent::Type::LifeLost, {m_ball.position().x, config::Height - 4.f}, sf::Color(255, 60, 90));

    if (m_score.isOutOfLives())
    {
        m_phase = Phase::GameOver;
        emit(GameEvent::Type::GameOver, {config::Width / 2.f, config::Height / 2.f});
        return;
    }
    attachBall();
}

void World::finishLevel()
{
    const sf::Vector2f middle{config::Width / 2.f, config::Height / 2.f};
    const int          bonus = m_score.addBonus(1000 * (m_level + 1));

    if (m_level + 1 >= LevelLibrary::count())
    {
        const int lifeBonus = m_score.addBonus(2000 * m_score.lives());
        m_phase             = Phase::Victory;
        emit(GameEvent::Type::Victory, middle, sf::Color::White, bonus + lifeBonus);
        return;
    }

    m_phase = Phase::LevelCleared;
    emit(GameEvent::Type::LevelCleared, middle, sf::Color::White, bonus);
}

int World::remainingBricks() const
{
    return static_cast<int>(
        std::count_if(m_bricks.begin(), m_bricks.end(), [](const Brick& brick) { return !brick.isSteel(); }));
}

void World::emit(GameEvent::Type type, sf::Vector2f position, sf::Color color, int points)
{
    m_events.push_back({type, position, color, points, m_score.multiplier()});
}

std::vector<GameEvent> World::takeEvents()
{
    return std::exchange(m_events, {});
}
} // namespace ark
