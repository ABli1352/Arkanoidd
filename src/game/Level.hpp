#pragma once

#include "game/Brick.hpp"

#include <string>
#include <vector>

namespace ark
{
struct LevelDefinition
{
    std::string              name;
    std::vector<std::string> rows; // '.' empty, '1'..'3' hit points, '#' steel
    float                    ballSpeed;
    float                    paddleWidth;
};

class LevelLibrary
{
public:
    [[nodiscard]] static int                    count();
    [[nodiscard]] static const LevelDefinition& get(int index);
    [[nodiscard]] static std::vector<Brick>     build(int index);
};
} // namespace ark
