#include "gfx/Effects.hpp"

#include "core/Config.hpp"
#include "core/MathUtils.hpp"
#include "gfx/Neon.hpp"

#include <algorithm>
#include <cmath>

namespace ark
{
namespace
{
constexpr std::size_t MaxParticles = 900;
constexpr std::size_t TrailLength  = 18;
constexpr float       LabelLife    = 0.9f;
} // namespace

Effects::Effects() : m_random(99u)
{
}

float Effects::randomRange(float low, float high)
{
    return std::uniform_real_distribution<float>(low, high)(m_random);
}

void Effects::clear()
{
    m_particles.clear();
    m_waves.clear();
    m_labels.clear();
    m_trail.clear();
    m_shake       = 0.f;
    m_flash       = 0.f;
    m_shakeOffset = {};
}

void Effects::sparks(sf::Vector2f position, sf::Color color, int count, float speed)
{
    for (int i = 0; i < count && m_particles.size() < MaxParticles; ++i)
    {
        const float life = randomRange(0.25f, 0.7f);
        m_particles.push_back({position,
                               math::fromAngle(randomRange(0.f, 2.f * config::Pi), randomRange(speed * 0.25f, speed)),
                               color,
                               randomRange(1.2f, 2.8f),
                               life,
                               life,
                               0.f,
                               0.f,
                               false});
    }
}

void Effects::shatter(sf::Vector2f position, sf::Vector2f size, sf::Color color)
{
    for (int i = 0; i < 12 && m_particles.size() < MaxParticles; ++i)
    {
        const sf::Vector2f offset{randomRange(-size.x / 2.f, size.x / 2.f), randomRange(-size.y / 2.f, size.y / 2.f)};
        const float        life = randomRange(0.5f, 1.f);
        m_particles.push_back({position + offset,
                               {offset.x * 4.f + randomRange(-50.f, 50.f), randomRange(-160.f, 60.f)},
                               color,
                               randomRange(3.f, 7.f),
                               life,
                               life,
                               randomRange(0.f, 6.28f),
                               randomRange(-12.f, 12.f),
                               true});
    }
}

void Effects::shockwave(sf::Vector2f position, sf::Color color, float maxRadius)
{
    m_waves.push_back({position, color, maxRadius, 0.f});
}

void Effects::floatingText(sf::Vector2f position, const std::string& text, sf::Color color, float size)
{
    m_labels.push_back({position, text, color, size, LabelLife});
}

void Effects::shake(float strength)
{
    m_shake = std::max(m_shake, strength);
}

void Effects::flash(sf::Color color, float strength)
{
    m_flashColor = color;
    m_flash      = std::max(m_flash, strength);
}

void Effects::trail(sf::Vector2f position)
{
    m_trail.push_front(position);
    if (m_trail.size() > TrailLength)
        m_trail.pop_back();
}

void Effects::update(float dt)
{
    for (Particle& p : m_particles)
    {
        p.life -= dt;
        p.velocity.y += (p.shard ? 520.f : 180.f) * dt;
        p.velocity *= std::exp(-1.6f * dt);
        p.position += p.velocity * dt;
        p.angle += p.spin * dt;
    }
    m_particles.erase(std::remove_if(m_particles.begin(), m_particles.end(), [](const Particle& p) { return p.life <= 0.f; }),
                      m_particles.end());

    for (Wave& wave : m_waves)
        wave.progress += dt * 2.6f;
    m_waves.erase(std::remove_if(m_waves.begin(), m_waves.end(), [](const Wave& w) { return w.progress >= 1.f; }),
                  m_waves.end());

    for (Label& label : m_labels)
    {
        label.life -= dt;
        label.position.y -= 42.f * dt;
    }
    m_labels.erase(std::remove_if(m_labels.begin(), m_labels.end(), [](const Label& l) { return l.life <= 0.f; }),
                   m_labels.end());

    m_shake       = std::max(0.f, m_shake - dt * 28.f);
    m_shakeOffset = m_shake > 0.f ? sf::Vector2f{randomRange(-m_shake, m_shake), randomRange(-m_shake, m_shake)}
                                  : sf::Vector2f{};
    m_flash       = std::max(0.f, m_flash - dt * 1.4f);
}

void Effects::drawTrail(sf::RenderTarget& target, sf::Color color, float radius) const
{
    for (std::size_t i = m_trail.size(); i-- > 0;)
    {
        const float t = 1.f - static_cast<float>(i) / TrailLength;
        neon::glowCircle(target, m_trail[i], radius * t * 0.7f, radius * t, color, 0.13f * t);
    }
}

void Effects::draw(sf::RenderTarget& target, const VectorFont& font) const
{
    for (const Wave& wave : m_waves)
    {
        const float radius = 6.f + wave.maxRadius * math::easeOutCubic(wave.progress);
        neon::ring(target, wave.position, radius, 5.f, neon::withAlpha(wave.color, (1.f - wave.progress) * 0.8f));
    }

    std::vector<sf::Vertex> vertices;
    vertices.reserve(m_particles.size() * 6);
    for (const Particle& p : m_particles)
    {
        const float        t     = p.life / p.maxLife;
        const sf::Color    color = neon::withAlpha(p.color, t);
        const float        angle = p.shard ? p.angle : std::atan2(p.velocity.y, p.velocity.x);
        const float        along = p.shard ? p.size : p.size + math::length(p.velocity) * 0.018f;
        const float        wide  = p.shard ? p.size * 0.55f : p.size * 0.6f;
        const sf::Vector2f u     = math::fromAngle(angle, along);
        const sf::Vector2f v     = math::fromAngle(angle + config::Pi / 2.f, wide);

        vertices.push_back({p.position - u, color});
        vertices.push_back({p.position - v, color});
        vertices.push_back({p.position + u, color});
        vertices.push_back({p.position - u, color});
        vertices.push_back({p.position + u, color});
        vertices.push_back({p.position + v, color});
    }
    if (!vertices.empty())
        target.draw(vertices.data(), vertices.size(), sf::PrimitiveType::Triangles, sf::RenderStates(sf::BlendAdd));

    for (const Label& label : m_labels)
    {
        TextStyle style;
        style.size  = label.size;
        style.color = neon::withAlpha(label.color, std::min(1.f, label.life / LabelLife * 1.8f));
        font.draw(target, label.text, label.position, style);
    }
}

void Effects::drawFlash(sf::RenderTarget& target) const
{
    if (m_flash <= 0.f)
        return;
    const sf::Color color = neon::withAlpha(m_flashColor, m_flash * 0.45f);
    neon::fillRect(target, {{-20.f, -20.f}, {config::Width + 40.f, config::Height + 40.f}}, color, color);
}
} // namespace ark
