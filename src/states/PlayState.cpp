#include "states/PlayState.hpp"

#include "core/Config.hpp"
#include "core/Game.hpp"
#include "core/MathUtils.hpp"
#include "game/Level.hpp"
#include "gfx/Neon.hpp"
#include "states/EndState.hpp"
#include "states/PauseState.hpp"

#include <algorithm>
#include <cmath>
#include <memory>
#include <random>
#include <string>

namespace ark
{
namespace
{
constexpr float IntroDuration      = 1.8f;
constexpr float LevelClearDuration = 2.6f;
constexpr float EndDelay           = 1.2f;

const sf::Color Cyan{0, 230, 255};
const sf::Color Magenta{255, 65, 190};
const sf::Color Yellow{250, 235, 80};
} // namespace

PlayState::PlayState(Game& game) : State(game), m_world(std::random_device{}())
{
    restart();
}

void PlayState::restart()
{
    m_world.startGame(m_game.settings().difficulty);
    m_effects.clear();
    m_endTimer       = 0.f;
    m_displayedScore = 0.f;
    startLevelIntro();
}

void PlayState::startLevelIntro()
{
    m_introTimer = IntroDuration;
    m_clearTimer = 0.f;
    m_effects.clearTrail();
}

void PlayState::pause()
{
    const World::Phase phase = m_world.phase();
    if (phase == World::Phase::Victory || phase == World::Phase::GameOver)
        return;
    m_game.push(std::make_unique<PauseState>(m_game, *this));
}

void PlayState::handleEvent(const sf::Event& event)
{
    if (event.is<sf::Event::FocusLost>())
    {
        pause();
    }
    else if (const auto* key = event.getIf<sf::Event::KeyPressed>())
    {
        if (key->code == sf::Keyboard::Key::Escape || key->scancode == sf::Keyboard::Scan::P)
            pause();
        else if (key->scancode == sf::Keyboard::Scan::Space || key->scancode == sf::Keyboard::Scan::Up
                 || key->scancode == sf::Keyboard::Scan::W)
            m_world.launch();
        else if (key->scancode == sf::Keyboard::Scan::R)
            restart();
    }
    else if (const auto* pressed = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (pressed->button == sf::Mouse::Button::Left)
            m_world.launch();
    }
}

int PlayState::readDirection() const
{
    if (!m_game.window().hasFocus())
        return 0;

    namespace Keyboard = sf::Keyboard;
    int direction = 0;
    if (Keyboard::isKeyPressed(Keyboard::Scan::A) || Keyboard::isKeyPressed(Keyboard::Scan::Left))
        --direction;
    if (Keyboard::isKeyPressed(Keyboard::Scan::D) || Keyboard::isKeyPressed(Keyboard::Scan::Right))
        ++direction;
    return direction;
}

void PlayState::update(float dt)
{
    m_world.update(dt, readDirection());
    processEvents();

    if (m_world.phase() == World::Phase::Playing && m_game.settings().ballTrail)
        m_effects.trail(m_world.ball().position());
    else
        m_effects.clearTrail();

    updateEffects(dt);

    if (m_world.phase() == World::Phase::LevelCleared)
    {
        m_clearTimer += dt;
        if (m_clearTimer >= LevelClearDuration)
        {
            m_world.advanceLevel();
            startLevelIntro();
        }
    }

    if (m_world.phase() == World::Phase::Victory || m_world.phase() == World::Phase::GameOver)
    {
        m_endTimer += dt;
        if (m_endTimer >= EndDelay)
        {
            const bool victory = m_world.phase() == World::Phase::Victory;
            const bool record  = m_game.submitScore(m_world.score().score());
            m_endTimer         = -1000000.f; // open the end screen only once
            m_game.push(std::make_unique<EndState>(m_game, *this, victory, m_world.score().score(), m_world.levelIndex() + 1, record));
        }
    }
}

void PlayState::updateEffects(float dt)
{
    m_time += dt;
    m_introTimer     = std::max(0.f, m_introTimer - dt);
    m_paddleGlow     = std::max(0.f, m_paddleGlow - dt * 4.f);
    m_displayedScore = math::approach(m_displayedScore, static_cast<float>(m_world.score().score()), 10.f, dt);
    m_effects.update(dt);
}

void PlayState::processEvents()
{
    AudioManager&   audio    = m_game.audio();
    const Settings& settings = m_game.settings();

    const auto sparks = [&](sf::Vector2f p, sf::Color c, int count, float speed)
    {
        if (settings.particles)
            m_effects.sparks(p, c, count, speed);
    };
    const auto shake = [&](float strength)
    {
        if (settings.screenShake)
            m_effects.shake(strength);
    };

    for (const GameEvent& event : m_world.takeEvents())
    {
        switch (event.type)
        {
            case GameEvent::Type::Launch:
                audio.play(SoundId::Launch);
                m_effects.shockwave(event.position, Cyan, 34.f);
                break;

            case GameEvent::Type::WallHit:
                audio.play(SoundId::Wall);
                sparks(event.position, event.color, 7, 160.f);
                break;

            case GameEvent::Type::PaddleHit:
                audio.play(SoundId::Paddle);
                m_paddleGlow = 1.f;
                sparks(event.position, event.color, 14, 220.f);
                m_effects.shockwave(event.position, event.color, 26.f);
                break;

            case GameEvent::Type::BrickHit:
                audio.play(SoundId::BrickHit);
                sparks(event.position, event.color, 10, 200.f);
                shake(1.5f);
                break;

            case GameEvent::Type::BrickDestroyed:
            {
                // The pitch climbs with the combo multiplier.
                audio.play(SoundId::BrickBreak, 0.92f + 0.09f * static_cast<float>(event.combo));
                if (settings.particles)
                    m_effects.shatter(event.position, {config::BrickWidth, config::BrickHeight}, event.color);
                sparks(event.position, event.color, 18, 280.f);
                m_effects.shockwave(event.position, event.color, 52.f);
                std::string label = "+" + std::to_string(event.points);
                if (event.combo > 1)
                    label += " X" + std::to_string(event.combo);
                m_effects.floatingText(event.position, label, neon::mix(event.color, sf::Color::White, 0.45f), 12.f);
                shake(3.f);
                break;
            }

            case GameEvent::Type::SteelHit:
                audio.play(SoundId::Steel);
                sparks(event.position, {220, 235, 255}, 12, 260.f);
                shake(2.f);
                break;

            case GameEvent::Type::LifeLost:
                audio.play(SoundId::LifeLost);
                sparks(event.position, event.color, 60, 420.f);
                m_effects.shockwave(event.position, event.color, 140.f);
                m_effects.flash(event.color, 0.55f);
                shake(10.f);
                break;

            case GameEvent::Type::LevelCleared:
                audio.play(SoundId::LevelClear);
                m_effects.flash(Cyan, 0.35f);
                for (int i = 0; i < 5; ++i)
                {
                    const sf::Vector2f p{160.f + 120.f * static_cast<float>(i), 190.f + static_cast<float>(i % 2) * 90.f};
                    sparks(p, i % 2 == 0 ? Cyan : Magenta, 40, 330.f);
                    m_effects.shockwave(p, i % 2 == 0 ? Cyan : Magenta, 90.f);
                }
                break;

            case GameEvent::Type::Victory:
                audio.play(SoundId::Victory);
                m_effects.flash(Yellow, 0.4f);
                break;

            case GameEvent::Type::GameOver:
                audio.play(SoundId::GameOver);
                break;
        }
    }
}

void PlayState::render(sf::RenderTarget& target, float alpha)
{
    const sf::View baseView = m_game.view();
    sf::View       shaken   = baseView;
    shaken.move(m_effects.shakeOffset());
    target.setView(shaken);

    static const sf::Color accents[] = {{0, 200, 255}, {180, 90, 255}, {40, 255, 165},
                                        {255, 65, 190}, {255, 150, 40}, {255, 60, 90}};
    const sf::Color        accent    = accents[m_world.levelIndex() % 6];
    m_game.background().draw(target, accent);

    // Walls
    const sf::FloatRect walls[] = {{{config::WallLeft - 4.f, config::WallTop - 4.f}, {4.f, config::Height}},
                                   {{config::WallRight, config::WallTop - 4.f}, {4.f, config::Height}},
                                   {{config::WallLeft - 4.f, config::WallTop - 4.f}, {config::WallRight - config::WallLeft + 8.f, 4.f}}};
    for (const sf::FloatRect& wall : walls)
    {
        neon::glowRoundedRect(target, wall, 2.f, 11.f, accent, 0.3f);
        neon::fillRoundedRect(target, wall, 2.f, neon::mix(accent, sf::Color::White, 0.3f), accent);
    }

    drawBricks(target);
    drawPaddle(target, alpha);
    m_effects.drawTrail(target, Cyan, config::BallRadius);
    drawBall(target, alpha);
    m_effects.draw(target, m_game.font());

    target.setView(baseView);
    m_effects.drawFlash(target);
    drawHud(target);
    drawMessages(target);
}

void PlayState::drawBricks(sf::RenderTarget& target) const
{
    for (const Brick& brick : m_world.bricks())
    {
        // Bricks drop into place one after another when a level starts.
        const float delay  = static_cast<float>(brick.row()) * 0.06f + static_cast<float>(brick.column()) * 0.025f;
        const float appear = math::easeOutCubic((brick.age() - delay) / 0.45f);
        if (appear <= 0.f)
            continue;

        sf::FloatRect rect = brick.bounds();
        rect.position.y -= (1.f - appear) * 60.f;
        const float squeeze = brick.flash() * 2.f;
        rect.position += {squeeze, squeeze * 0.5f};
        rect.size -= {squeeze * 2.f, squeeze};

        const sf::Color base  = neon::mix(brick.color(), sf::Color::White, brick.flash() * 0.8f);
        const float     pulse = 0.5f + 0.5f * std::sin(m_time * 2.f - static_cast<float>(brick.column() + brick.row()) * 0.5f);

        if (brick.isSteel())
        {
            neon::glowRoundedRect(target, rect, 4.f, 7.f, base, 0.12f * appear);
            neon::fillRoundedRect(target, rect, 4.f, neon::withAlpha(neon::mix(base, sf::Color::White, 0.3f), appear),
                                  neon::withAlpha(neon::mix(base, sf::Color::Black, 0.6f), appear));
            neon::strokeRoundedRect(target, rect, 4.f, 1.5f, neon::withAlpha(sf::Color(210, 225, 255), appear));
            for (const float x : {rect.position.x + 8.f, rect.position.x + rect.size.x - 8.f})
                neon::fillCircle(target, {x, rect.position.y + rect.size.y / 2.f}, 2.2f, neon::withAlpha({35, 40, 60}, appear));
            continue;
        }

        neon::glowRoundedRect(target, rect, 6.f, 9.f + 3.f * pulse, base, (0.2f + 0.1f * pulse + brick.flash() * 0.35f) * appear);
        neon::fillRoundedRect(target, rect, 6.f, neon::withAlpha(neon::mix(base, sf::Color::White, 0.3f), appear),
                              neon::withAlpha(neon::mix(base, sf::Color::Black, 0.45f), appear));
        neon::strokeRoundedRect(target, rect, 6.f, 1.5f, neon::withAlpha(neon::mix(base, sf::Color::White, 0.55f), appear));
        neon::fillRoundedRect(target, {rect.position + sf::Vector2f{7.f, 3.f}, {rect.size.x - 14.f, 4.f}}, 2.f,
                              neon::withAlpha(sf::Color::White, 0.4f * appear), neon::withAlpha(sf::Color::White, 0.08f * appear));

        // Dots show how many hits a tough brick still needs.
        if (brick.hitPoints() > 1)
        {
            const float middle = rect.position.x + rect.size.x / 2.f;
            for (int i = 0; i < brick.hitPoints(); ++i)
            {
                const float x = middle + (static_cast<float>(i) - static_cast<float>(brick.hitPoints() - 1) / 2.f) * 10.f;
                neon::fillCircle(target, {x, rect.position.y + 14.f}, 2.4f, neon::withAlpha(sf::Color::White, 0.9f * appear));
            }
        }
    }
}

void PlayState::drawPaddle(sf::RenderTarget& target, float alpha) const
{
    const Paddle&       paddle = m_world.paddle();
    const float         x      = paddle.interpolatedX(alpha);
    const sf::FloatRect rect{{x - paddle.width() / 2.f, config::PaddleY}, {paddle.width(), config::PaddleHeight}};

    neon::glowRoundedRect(target, rect, 7.f, 16.f + 8.f * m_paddleGlow, Cyan, 0.35f + 0.3f * m_paddleGlow);
    neon::fillRoundedRect(target, rect, 7.f, neon::mix({190, 250, 255}, sf::Color::White, m_paddleGlow), {0, 135, 210});
    for (const float offset : {-1.f, 1.f})
    {
        const sf::Vector2f cap{x + offset * (paddle.width() / 2.f - 11.f), config::PaddleY + config::PaddleHeight / 2.f};
        neon::fillCircle(target, cap, 3.5f, Magenta);
        neon::glowCircle(target, cap, 3.f, 8.f, Magenta, 0.4f);
    }
}

void PlayState::drawBall(sf::RenderTarget& target, float alpha) const
{
    const World::Phase phase = m_world.phase();
    if (phase == World::Phase::GameOver)
        return;

    sf::Vector2f position = m_world.ball().interpolated(alpha);
    if (phase == World::Phase::Serving)
        position.x = m_world.paddle().interpolatedX(alpha);

    neon::glowCircle(target, position, config::BallRadius, 18.f, Cyan, 0.4f);
    neon::fillCircle(target, position, config::BallRadius, {225, 252, 255});
    neon::fillCircle(target, position - sf::Vector2f{2.f, 2.f}, 2.5f, sf::Color::White);
}

void PlayState::drawHud(sf::RenderTarget& target) const
{
    const VectorFont&  font  = m_game.font();
    const ScoreKeeper& score = m_world.score();

    neon::fillRect(target, {{0.f, 0.f}, {config::Width, 52.f}}, {8, 8, 22, 235}, {8, 8, 22, 150});

    font.draw(target, "SCORE", {24.f, 14.f}, {9.f, {130, 145, 195}, 0.1f, Align::Left});
    font.draw(target, std::to_string(static_cast<int>(std::lround(m_displayedScore))), {24.f, 35.f},
              {19.f, Cyan, 0.4f, Align::Left});

    font.draw(target, "BEST", {190.f, 14.f}, {9.f, {130, 145, 195}, 0.1f, Align::Left});
    font.draw(target, std::to_string(std::max(m_game.bestScore(), score.score())), {190.f, 35.f},
              {15.f, Yellow, 0.25f, Align::Left});

    font.draw(target, "LEVEL " + std::to_string(m_world.levelIndex() + 1) + " / " + std::to_string(LevelLibrary::count()),
              {430.f, 17.f}, {14.f, sf::Color::White, 0.3f});
    font.draw(target, LevelLibrary::get(m_world.levelIndex()).name, {430.f, 38.f}, {9.f, {190, 140, 255}, 0.2f});

    font.draw(target, "LIVES", {776.f, 14.f}, {9.f, {130, 145, 195}, 0.1f, Align::Right});
    for (int i = 0; i < config::StartingLives; ++i)
    {
        const sf::Vector2f center{766.f - static_cast<float>(i) * 25.f, 35.f};
        if (i < score.lives())
        {
            const float pulse = score.lives() == 1 ? 0.5f + 0.5f * std::sin(m_time * 8.f) : 0.3f;
            neon::glowCircle(target, center, 6.f, 9.f, Magenta, 0.2f + 0.35f * pulse);
            neon::fillCircle(target, center, 7.f, {255, 135, 215});
        }
        else
        {
            neon::ring(target, center, 6.f, 1.5f, {120, 60, 100});
        }
    }

    if (score.multiplier() > 1)
        font.draw(target, "COMBO X" + std::to_string(score.multiplier()), {620.f, 35.f},
                  {11.f + 1.5f * std::sin(m_time * 10.f), Yellow, 0.5f});
}

void PlayState::drawMessages(sf::RenderTarget& target) const
{
    const VectorFont& font = m_game.font();

    if (m_world.phase() == World::Phase::Serving)
    {
        if (m_introTimer > 0.f)
        {
            const float fade = std::min(1.f, m_introTimer / 0.4f);
            font.draw(target, "LEVEL " + std::to_string(m_world.levelIndex() + 1), {400.f, 380.f},
                      {38.f, neon::withAlpha(Cyan, fade), 0.45f * fade});
            font.draw(target, LevelLibrary::get(m_world.levelIndex()).name, {400.f, 425.f},
                      {16.f, neon::withAlpha(Magenta, fade), 0.3f * fade});
        }
        const float blink = 0.6f + 0.4f * std::sin(m_time * 4.f);
        font.draw(target, "PRESS SPACE TO LAUNCH", {400.f, 495.f}, {13.f, neon::withAlpha(sf::Color::White, blink), 0.2f});
    }

    if (m_world.phase() == World::Phase::LevelCleared)
    {
        const float scale = math::easeOutCubic(m_clearTimer / 0.5f);
        font.draw(target, "LEVEL CLEAR!", {400.f, 335.f}, {20.f + 24.f * scale, Yellow, 0.5f});
        font.draw(target, "GET READY FOR THE NEXT ONE", {400.f, 390.f}, {13.f, sf::Color::White, 0.2f});
    }
}
} // namespace ark
