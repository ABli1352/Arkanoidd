#include "gfx/VectorFont.hpp"

#include "core/Config.hpp"
#include "core/MathUtils.hpp"
#include "gfx/Neon.hpp"

#include <cctype>
#include <cmath>
#include <sstream>

namespace ark
{
namespace
{
constexpr float GridHeight = 6.f;
constexpr float Spacing    = 1.7f; // gap between letters in grid units

void addTriangle(std::vector<sf::Vertex>& v, sf::Vector2f a, sf::Color ca, sf::Vector2f b, sf::Color cb, sf::Vector2f c, sf::Color cc)
{
    v.push_back({a, ca});
    v.push_back({b, cb});
    v.push_back({c, cc});
}

void addSegment(std::vector<sf::Vertex>& v, sf::Vector2f a, sf::Vector2f b, float half, sf::Color center, sf::Color edge)
{
    const sf::Vector2f direction = math::normalized(b - a);
    const sf::Vector2f side{-direction.y * half, direction.x * half};
    for (const float sign : {1.f, -1.f})
    {
        const sf::Vector2f offset = side * sign;
        addTriangle(v, a, center, a + offset, edge, b + offset, edge);
        addTriangle(v, a, center, b + offset, edge, b, center);
    }
}

void addDisc(std::vector<sf::Vertex>& v, sf::Vector2f p, float radius, sf::Color center, sf::Color edge)
{
    constexpr int segments = 10;
    for (int i = 0; i < segments; ++i)
    {
        const float a = static_cast<float>(i) / segments * 2.f * config::Pi;
        const float b = static_cast<float>(i + 1) / segments * 2.f * config::Pi;
        addTriangle(v, p, center, p + math::fromAngle(a, radius), edge, p + math::fromAngle(b, radius), edge);
    }
}
} // namespace

VectorFont::VectorFont()
{
    add('A', 4, "0,6 0,2 2,0 4,2 4,6;0,4 4,4");
    add('B', 4, "0,0 3,0 4,1 4,2 3,3 0,3;3,3 4,4 4,5 3,6 0,6 0,0");
    add('C', 4, "4,1 3,0 1,0 0,1 0,5 1,6 3,6 4,5");
    add('D', 4, "0,0 2.5,0 4,1.5 4,4.5 2.5,6 0,6 0,0");
    add('E', 4, "4,0 0,0 0,6 4,6;0,3 3,3");
    add('F', 4, "4,0 0,0 0,6;0,3 3,3");
    add('G', 4, "4,1 3,0 1,0 0,1 0,5 1,6 3,6 4,5 4,3 2.3,3");
    add('H', 4, "0,0 0,6;4,0 4,6;0,3 4,3");
    add('I', 2, "0,0 2,0;1,0 1,6;0,6 2,6");
    add('J', 4, "4,0 4,5 3,6 1,6 0,5");
    add('K', 4, "0,0 0,6;4,0 0,3.5;1.5,2.5 4,6");
    add('L', 4, "0,0 0,6 4,6");
    add('M', 5, "0,6 0,0 2.5,3 5,0 5,6");
    add('N', 4, "0,6 0,0 4,6 4,0");
    add('O', 4, "1,0 3,0 4,1 4,5 3,6 1,6 0,5 0,1 1,0");
    add('P', 4, "0,6 0,0 3,0 4,1 4,2 3,3 0,3");
    add('Q', 4, "1,0 3,0 4,1 4,5 3,6 1,6 0,5 0,1 1,0;2.5,4.5 4,6");
    add('R', 4, "0,6 0,0 3,0 4,1 4,2 3,3 0,3;2,3 4,6");
    add('S', 4, "4,1 3,0 1,0 0,1 0,2 1,3 3,3 4,4 4,5 3,6 1,6 0,5");
    add('T', 4, "0,0 4,0;2,0 2,6");
    add('U', 4, "0,0 0,5 1,6 3,6 4,5 4,0");
    add('V', 4, "0,0 2,6 4,0");
    add('W', 6, "0,0 1.5,6 3,2 4.5,6 6,0");
    add('X', 4, "0,0 4,6;4,0 0,6");
    add('Y', 4, "0,0 2,3 4,0;2,3 2,6");
    add('Z', 4, "0,0 4,0 0,6 4,6");

    add('0', 4, "1,0 3,0 4,1 4,5 3,6 1,6 0,5 0,1 1,0;1.2,4.2 2.8,1.8");
    add('1', 4, "0.8,1.2 2,0 2,6;0.8,6 3.2,6");
    add('2', 4, "0,1 1,0 3,0 4,1 4,2 0,6 4,6");
    add('3', 4, "0,0 4,0 2,2.5 3,2.5 4,3.5 4,5 3,6 1,6 0,5");
    add('4', 4, "3,6 3,0 0,4 4,4");
    add('5', 4, "4,0 0,0 0,2.7 3,2.7 4,3.7 4,5 3,6 0,6");
    add('6', 4, "3.5,0 1.5,0 0,2 0,5 1,6 3,6 4,5 4,4 3,3 0,3");
    add('7', 4, "0,0 4,0 1.5,6");
    add('8', 4, "1,0 3,0 4,1 4,2 3,3 1,3 0,2 0,1 1,0;1,3 0,4 0,5 1,6 3,6 4,5 4,4 3,3");
    add('9', 4, "4,3 1,3 0,2 0,1 1,0 3,0 4,1 4,4 2.5,6 0.5,6");

    add(':', 0.4f, "0.2,1.8 0.2,1.9;0.2,4.5 0.2,4.6");
    add('.', 0.4f, "0.2,5.9 0.2,6");
    add(',', 0.8f, "0.6,5.6 0.1,6.8");
    add('!', 0.4f, "0.2,0 0.2,4;0.2,5.9 0.2,6");
    add('?', 4, "0,1 1,0 3,0 4,1 4,2 2,3.5 2,4.2;2,5.9 2,6");
    add('-', 3, "0,3 3,3");
    add('+', 3, "0,3 3,3;1.5,1.5 1.5,4.5");
    add('/', 3, "0,6 3,0");
    add('%', 4, "0,6 4,0;0.5,0.5 0.6,0.6;3.4,5.4 3.5,5.5");
    add('<', 3, "3,0.8 0,3 3,5.2");
    add('>', 3, "0,0.8 3,3 0,5.2");
    add('(', 1.5f, "1.5,0 0,1.5 0,4.5 1.5,6");
    add(')', 1.5f, "0,0 1.5,1.5 1.5,4.5 0,6");
    add('\'', 0.4f, "0.2,0 0.2,1.5");
    add('|', 0.4f, "0.2,0 0.2,6");

    m_blank.width = 2.5f;
}

void VectorFont::add(char symbol, float width, const std::string& definition)
{
    Glyph glyph;
    glyph.width = width;

    std::istringstream strokes(definition);
    std::string        stroke;
    while (std::getline(strokes, stroke, ';'))
    {
        std::istringstream        pairs(stroke);
        std::vector<sf::Vector2f> points;
        sf::Vector2f              point;
        char                      comma = 0;
        while (pairs >> point.x >> comma >> point.y)
            points.push_back(point);
        glyph.strokes.push_back(std::move(points));
    }
    m_glyphs.emplace(symbol, std::move(glyph));
}

const VectorFont::Glyph& VectorFont::glyph(char symbol) const
{
    const auto upper = static_cast<char>(std::toupper(static_cast<unsigned char>(symbol)));
    const auto found = m_glyphs.find(upper);
    return found != m_glyphs.end() ? found->second : m_blank;
}

float VectorFont::width(const std::string& text, float size) const
{
    float units = 0.f;
    for (std::size_t i = 0; i < text.size(); ++i)
        units += glyph(text[i]).width + (i + 1 < text.size() ? Spacing : 0.f);
    return units * size / GridHeight;
}

void VectorFont::draw(sf::RenderTarget& target, const std::string& text, sf::Vector2f position, const TextStyle& style) const
{
    const float scale = style.size / GridHeight;
    float       x     = position.x;
    if (style.align == Align::Center)
        x -= width(text, style.size) / 2.f;
    else if (style.align == Align::Right)
        x -= width(text, style.size);
    const float y = position.y - style.size / 2.f;

    const float     half      = std::max(0.8f, style.size * style.weight / 2.f);
    const float     alpha     = static_cast<float>(style.color.a) / 255.f;
    const sf::Color glowIn    = neon::withAlpha(style.color, style.glow * alpha);
    const sf::Color glowOut   = neon::withAlpha(style.color, 0.f);
    const sf::Color core      = style.color;
    const float     glowWidth = half * 4.f;

    std::vector<sf::Vertex> halo;
    std::vector<sf::Vertex> solid;

    for (const char symbol : text)
    {
        const Glyph& current = glyph(symbol);
        for (const auto& stroke : current.strokes)
        {
            for (std::size_t i = 0; i < stroke.size(); ++i)
            {
                const sf::Vector2f p{x + stroke[i].x * scale, y + stroke[i].y * scale};
                addDisc(solid, p, half, core, core);
                if (i + 1 == stroke.size())
                    continue;
                const sf::Vector2f q{x + stroke[i + 1].x * scale, y + stroke[i + 1].y * scale};
                addSegment(solid, p, q, half, core, core);
                if (style.glow > 0.f)
                    addSegment(halo, p, q, glowWidth, glowIn, glowOut);
            }
        }
        x += (current.width + Spacing) * scale;
    }

    if (!halo.empty())
        target.draw(halo.data(), halo.size(), sf::PrimitiveType::Triangles, sf::RenderStates(sf::BlendAdd));
    if (!solid.empty())
        target.draw(solid.data(), solid.size(), sf::PrimitiveType::Triangles);
}
} // namespace ark
