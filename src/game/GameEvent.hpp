#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>

namespace ark
{
// The simulation reports what happened; the presentation layer turns it into effects and sound.
struct GameEvent
{
    enum class Type
    {
        Launch,
        WallHit,
        PaddleHit,
        BrickHit,
        BrickDestroyed,
        SteelHit,
        LifeLost,
        LevelCleared,
        Victory,
        GameOver
    };

    Type         type;
    sf::Vector2f position{};
    sf::Color    color = sf::Color::White;
    int          points = 0;
    int          combo  = 0;
};
} // namespace ark
