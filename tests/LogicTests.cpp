#include "audio/SoundSynth.hpp"
#include "core/Config.hpp"
#include "core/MathUtils.hpp"
#include "game/Collision.hpp"
#include "game/Level.hpp"
#include "game/World.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <queue>
#include <random>
#include <set>
#include <string>
#include <utility>

using namespace ark;

namespace
{
int failures = 0;

void check(bool condition, const std::string& message)
{
    if (!condition)
    {
        std::cerr << "FAIL: " << message << '\n';
        ++failures;
    }
}

// Every breakable brick must be reachable without passing through steel.
void testLevelsReachable()
{
    for (int index = 0; index < LevelLibrary::count(); ++index)
    {
        const auto& rows   = LevelLibrary::get(index).rows;
        const int   height = static_cast<int>(rows.size());
        const int   width  = config::BrickColumns;
        for (const auto& row : rows)
            check(static_cast<int>(row.size()) == width, "row width, level " + std::to_string(index + 1));

        std::set<std::pair<int, int>>   seen;
        std::queue<std::pair<int, int>> open;
        for (int c = 0; c < width; ++c)
            open.push({height, c}); // the empty row below the level
        while (!open.empty())
        {
            const auto [r, c] = open.front();
            open.pop();
            if (r < -1 || r > height || c < 0 || c >= width || !seen.insert({r, c}).second)
                continue;
            if (r >= 0 && r < height && rows[r][c] == '#')
                continue;
            open.push({r + 1, c});
            open.push({r - 1, c});
            open.push({r, c + 1});
            open.push({r, c - 1});
        }
        for (int r = 0; r < height; ++r)
            for (int c = 0; c < width; ++c)
                if (rows[r][c] != '.' && rows[r][c] != '#')
                    check(seen.count({r, c}) == 1, "unreachable brick, level " + std::to_string(index + 1));
    }
}

void testCollision()
{
    const sf::FloatRect rect{{100.f, 100.f}, {50.f, 20.f}};
    check(!circleVsRect({50.f, 50.f}, 7.f, rect), "distant circle must not collide");
    const auto top = circleVsRect({120.f, 95.f}, 7.f, rect);
    check(top && top->normal.y < -0.99f && std::abs(top->depth - 2.f) < 0.001f, "top contact");
    const auto inside = circleVsRect({102.f, 110.f}, 7.f, rect);
    check(inside && inside->normal.x < -0.99f, "centre inside exits through the nearest side");
}

void testLivesAndRestart()
{
    World world(5);
    for (int life = config::StartingLives; life > 0; --life)
    {
        check(world.score().lives() == life, "life count");
        world.launch();
        // Run away from the ball until it is lost.
        for (int i = 0; i < 120 * 60 && world.phase() == World::Phase::Playing; ++i)
            world.update(config::FixedStep, world.ball().position().x < 400.f ? 1 : -1);
        check(world.phase() != World::Phase::Playing, "ball should eventually be lost");
        if (world.phase() == World::Phase::LevelCleared)
            return;
    }
    check(world.phase() == World::Phase::GameOver, "game over after three lost balls");
    world.startGame(Difficulty::Hard);
    check(world.phase() == World::Phase::Serving && world.score().lives() == 3 && world.score().score() == 0
              && world.levelIndex() == 0,
          "restart resets the session");
}

// A simple bot plays the whole game, proving every level can be finished.
void testBotCompletesGame(Difficulty difficulty, unsigned seed)
{
    World world(seed);
    world.startGame(difficulty);
    std::mt19937                          random(seed);
    std::uniform_real_distribution<float> aim(-0.85f, 0.85f);
    float                                 offset = 0.f;
    long                                  steps  = 0;
    constexpr long                        limit  = 120L * 60L * 60L; // one simulated hour

    while (world.phase() != World::Phase::Victory && world.phase() != World::Phase::GameOver && steps++ < limit)
    {
        if (world.phase() == World::Phase::Serving)
            world.launch();
        if (world.phase() == World::Phase::LevelCleared)
            world.advanceLevel();

        const float target = world.ball().position().x - offset * world.paddle().width() / 2.f;
        const float delta  = target - world.paddle().center().x;
        world.update(config::FixedStep, delta > 6.f ? 1 : (delta < -6.f ? -1 : 0));

        for (const GameEvent& event : world.takeEvents())
            if (event.type == GameEvent::Type::PaddleHit)
                offset = aim(random);

        const sf::Vector2f p = world.ball().position();
        check(std::isfinite(p.x) && std::isfinite(p.y), "finite ball position");
        check(p.x > config::WallLeft - 8.f && p.x < config::WallRight + 8.f && p.y > config::WallTop - 8.f,
              "ball stays inside the walls");
        if (failures > 0)
            return;
    }
    std::cout << profileFor(difficulty).name << " seed " << seed << ": level " << world.levelIndex() + 1 << ", score "
              << world.score().score() << ", lives " << world.score().lives() << ", minutes "
              << static_cast<float>(steps) / 120.f / 60.f << '\n';
    check(world.phase() == World::Phase::Victory, "bot should finish all levels");
}

void testSounds()
{
    for (int i = 0; i < static_cast<int>(SoundId::Count); ++i)
        check(SoundSynth::generate(static_cast<SoundId>(i)).size() > 1000, "sound has samples");
}
} // namespace

int main()
{
    testLevelsReachable();
    testCollision();
    testLivesAndRestart();
    for (unsigned seed = 1; seed <= 3; ++seed)
    {
        testBotCompletesGame(Difficulty::Easy, seed);
        testBotCompletesGame(Difficulty::Normal, seed);
        testBotCompletesGame(Difficulty::Hard, seed);
    }
    testSounds();

    if (failures != 0)
        return EXIT_FAILURE;
    std::cout << "All tests passed\n";
    return EXIT_SUCCESS;
}
