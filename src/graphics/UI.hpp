#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <memory>

// Small immediate-mode UI toolkit: rounded panels, buttons, text, bars.
class UI
{
public:
    enum class Align { Left, Center, Right };
    enum class Btn { Green, Pink, Gray, Gold, Brown, Red, White };

private:
    static std::unique_ptr<sf::Font> regularFont;
    static std::unique_ptr<sf::Font> boldFont;
    static std::unique_ptr<sf::Font> tryLoad(const std::vector<std::string>& paths);
    static sf::Color shade(sf::Color color, float factor);
    static void styleColors(Btn style, sf::Color& top, sf::Color& text);
    static void appendWord(std::vector<std::string>& lines, std::string& line,
                           std::string& word, unsigned size, float maxWidth, bool bold);

public:
    // palette
    // Soft watercolor café palette (legible warm cocoa instead of hard black outlines).
    static const sf::Color ink;
    static const sf::Color cream;
    static const sf::Color pinkLight;
    static const sf::Color pink;
    static const sf::Color pinkDark;
    static const sf::Color brown;
    static const sf::Color green;
    static const sf::Color gold;

    static void init();                                   // loads the fonts (call once, after the window exists)
    static const sf::Font* font(bool bold = true);

    static float textWidth(const std::string& str, unsigned size, bool bold = true);
    static void text(sf::RenderTarget& target, const std::string& str, sf::Vector2f pos, unsigned size, sf::Color color,
              Align align = Align::Left, bool bold = true, sf::Color outline = sf::Color::Transparent, float outlineWidth = 0.f);
    static void textCentered(sf::RenderTarget& target, const std::string& str, sf::Vector2f center, unsigned size, sf::Color color,
                      bool bold = true, sf::Color outline = sf::Color::Transparent, float outlineWidth = 0.f);
    static std::vector<std::string> wrap(const std::string& str, unsigned size, float maxWidth, bool bold = false);

    static void roundRect(sf::RenderTarget& target, sf::Vector2f pos, sf::Vector2f size, float radius, sf::Color fill,
                   sf::Color outline = sf::Color::Transparent, float outlineWidth = 0.f);
    static void roundRect(sf::RenderTarget& target, const sf::FloatRect& rect, float radius,
                          sf::Color fill, sf::Color outline = sf::Color::Transparent,
                          float outlineWidth = 0.f);
    static void circle(sf::RenderTarget& target, sf::Vector2f center, float radius, sf::Color fill,
                sf::Color outline = sf::Color::Transparent, float outlineWidth = 0.f);
    static void triangle(sf::RenderTarget& target, sf::Vector2f a, sf::Vector2f b, sf::Vector2f c, sf::Color fill);

    static void bar(sf::RenderTarget& target, sf::Vector2f pos, sf::Vector2f size, float fraction, sf::Color fill,
             sf::Color back = sf::Color(70, 40, 45, 200));
    static sf::Color patienceColor(float fraction);

    // Drawn button; returns nothing, hit testing is done by the caller with rect.contains().
    static void button(sf::RenderTarget& target, const sf::FloatRect& rect, const std::string& label, Btn style, bool hovered,
                bool enabled = true, unsigned size = 18, const std::string& icon = "");
    static void pill(sf::RenderTarget& target, const std::string& str, sf::Vector2f center, unsigned size, sf::Color fill,
              sf::Color textColor, const std::string& icon = "");

    // Decorated panel with a title ribbon. Returns the close-button rect.
    static sf::FloatRect panelFrame(sf::RenderTarget& target, const sf::FloatRect& rect, const std::string& title, bool hoverClose);

    static void dim(sf::RenderTarget& target, int alpha);   // full-screen dark overlay behind modal panels
};
