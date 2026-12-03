#pragma once

#include <SFML/Graphics.hpp>

#include <map>
#include <string>
#include <vector>

namespace ark
{
enum class Align
{
    Left,
    Center,
    Right
};

struct TextStyle
{
    float     size  = 20.f; // capital letter height in pixels
    sf::Color color = sf::Color::White;
    float     glow  = 0.35f;
    Align     align = Align::Center;
    float     weight = 0.13f; // stroke thickness relative to size
};

// A neon stroke font defined in code: the game needs no .ttf files.
// Supports Latin letters (drawn as capitals), digits and basic punctuation.
class VectorFont
{
public:
    VectorFont();

    // position.y is the vertical centre of the text.
    void draw(sf::RenderTarget& target, const std::string& text, sf::Vector2f position, const TextStyle& style) const;

    [[nodiscard]] float width(const std::string& text, float size) const;

private:
    struct Glyph
    {
        float                                  width = 4.f; // in grid units; height is always 6
        std::vector<std::vector<sf::Vector2f>> strokes;
    };

    void                       add(char symbol, float width, const std::string& definition);
    [[nodiscard]] const Glyph& glyph(char symbol) const;

    std::map<char, Glyph> m_glyphs;
    Glyph                 m_blank;
};
} // namespace ark
