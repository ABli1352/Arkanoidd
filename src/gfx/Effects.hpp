#pragma once

#include "gfx/VectorFont.hpp"

#include <SFML/Graphics.hpp>

#include <deque>
#include <random>
#include <string>
#include <vector>

namespace ark
{
// Collision sparks, shards, shockwaves, floating texts, ball trail, screen shake and flash.
class Effects
{
public:
    Effects();

    void clear();
    void update(float dt);

    void sparks(sf::Vector2f position, sf::Color color, int count, float speed);
    void shatter(sf::Vector2f position, sf::Vector2f size, sf::Color color);
    void shockwave(sf::Vector2f position, sf::Color color, float maxRadius);
    void floatingText(sf::Vector2f position, const std::string& text, sf::Color color, float size);
    void shake(float strength);
    void flash(sf::Color color, float strength);
    void trail(sf::Vector2f position);
    void clearTrail() { m_trail.clear(); }

    void drawTrail(sf::RenderTarget& target, sf::Color color, float radius) const;
    void draw(sf::RenderTarget& target, const VectorFont& font) const;
    void drawFlash(sf::RenderTarget& target) const;

    [[nodiscard]] sf::Vector2f shakeOffset() const { return m_shakeOffset; }

private:
    struct Particle
    {
        sf::Vector2f position;
        sf::Vector2f velocity;
        sf::Color    color;
        float        size;
        float        life;
        float        maxLife;
        float        angle;
        float        spin;
        bool         shard;
    };

    struct Wave
    {
        sf::Vector2f position;
        sf::Color    color;
        float        maxRadius;
        float        progress;
    };

    struct Label
    {
        sf::Vector2f position;
        std::string  text;
        sf::Color    color;
        float        size;
        float        life;
    };

    [[nodiscard]] float randomRange(float low, float high);

    std::mt19937             m_random;
    std::vector<Particle>    m_particles;
    std::vector<Wave>        m_waves;
    std::vector<Label>       m_labels;
    std::deque<sf::Vector2f> m_trail;
    sf::Vector2f             m_shakeOffset;
    sf::Color                m_flashColor = sf::Color::White;
    float                    m_shake      = 0.f;
    float                    m_flash      = 0.f;
};
} // namespace ark
