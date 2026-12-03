#include "game/Level.hpp"

#include "core/Config.hpp"

#include <algorithm>

namespace ark
{
namespace
{
const std::vector<LevelDefinition>& definitions()
{
    static const std::vector<LevelDefinition> levels = {
        {"FIRST LIGHT",
         {"1111111111",
          "1111111111",
          "1111111111",
          "1111111111",
          "1111111111"},
         330.f,
         124.f},
        {"PYRAMID",
         {"....22....",
          "...1111...",
          "..111111..",
          ".11222211.",
          "1111111111",
          "2222222222"},
         355.f,
         116.f},
        {"CHECKMATE",
         {"2.2.2.2.2.",
          ".1.1.1.1.1",
          "1.1.1.1.1.",
          ".2.2.2.2.2",
          "1.1.1.1.1.",
          ".1.1.1.1.1",
          "##......##"},
         380.f,
         108.f},
        {"INVADER",
         {"..2....2..",
          "...2..2...",
          "..222222..",
          ".22.22.22.",
          "2222222222",
          "2.111111.2",
          "2.2....2.2",
          "...22.22.."},
         405.f,
         100.f},
        {"FORTRESS",
         {"3333333333",
          "3........3",
          "3.222222.3",
          "3.211112.3",
          "3.222222.3",
          "3........3",
          "###.##.###"},
         430.f,
         92.f},
        {"NEON CORE",
         {"3.33..33.3",
          "3322222233",
          ".32111123.",
          "#32133123#",
          ".32111123.",
          "3322222233",
          "..........",
          ".##....##."},
         455.f,
         84.f},
    };
    return levels;
}
} // namespace

int LevelLibrary::count()
{
    return static_cast<int>(definitions().size());
}

const LevelDefinition& LevelLibrary::get(int index)
{
    return definitions()[static_cast<std::size_t>(std::clamp(index, 0, count() - 1))];
}

std::vector<Brick> LevelLibrary::build(int index)
{
    const LevelDefinition& level = get(index);

    constexpr float gridWidth = config::BrickColumns * config::BrickWidth + (config::BrickColumns - 1) * config::BrickGap;
    constexpr float left      = (config::Width - gridWidth) / 2.f;

    std::vector<Brick> bricks;
    for (std::size_t row = 0; row < level.rows.size(); ++row)
    {
        for (std::size_t column = 0; column < level.rows[row].size(); ++column)
        {
            const char cell = level.rows[row][column];
            if (cell == '.')
                continue;

            const int           hitPoints = cell == '#' ? 0 : cell - '0';
            const sf::FloatRect bounds{{left + static_cast<float>(column) * (config::BrickWidth + config::BrickGap),
                                        config::BrickTop + static_cast<float>(row) * (config::BrickHeight + config::BrickGap)},
                                       {config::BrickWidth, config::BrickHeight}};
            bricks.emplace_back(bounds, hitPoints, static_cast<int>(row), static_cast<int>(column));
        }
    }
    return bricks;
}
} // namespace ark
