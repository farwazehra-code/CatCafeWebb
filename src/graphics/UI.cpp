// Buttons, text, bars, and reusable shapes.
#include "UI.hpp"
#include "Assets.hpp"
#include "Layout.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>

std::unique_ptr<sf::Font> UI::regularFont;
std::unique_ptr<sf::Font> UI::boldFont;

std::unique_ptr<sf::Font> UI::tryLoad(const std::vector<std::string>& paths)
{
    for (const std::string& path : paths)
    {
        auto candidate = std::make_unique<sf::Font>();
        if (candidate->openFromFile(path)) return candidate;
    }
    return nullptr;
}

sf::Color UI::shade(sf::Color color, float factor)
{
    int red = static_cast<int>(std::clamp(color.r * factor, 0.f, 255.f));
    int green = static_cast<int>(std::clamp(color.g * factor, 0.f, 255.f));
    int blue = static_cast<int>(std::clamp(color.b * factor, 0.f, 255.f));
    return sf::Color(red, green, blue, color.a);
}

void UI::styleColors(Btn style, sf::Color& top, sf::Color& text)
{
    text = sf::Color::White;
    switch (style)
    {
    case Btn::Green: top = sf::Color(163, 204, 137); text = UI::ink; break;
    case Btn::Pink: top = sf::Color(239, 143, 159); break;
    case Btn::Gold: top = sf::Color(255, 210, 121); text = UI::ink; break;
    case Btn::Brown: top = sf::Color(186, 140, 114); break;
    case Btn::Red: top = sf::Color(232, 135, 131); break;
    case Btn::White: top = sf::Color(255, 248, 235); text = UI::ink; break;
    default: top = sf::Color(192, 171, 169); break;
    }
}

void UI::init()
{
    std::string reg = Assets::path("fonts/Poppins-Regular.ttf");
    std::string bold = Assets::path("fonts/Poppins-Bold.ttf");
    const std::vector<std::string> fallback = {
        "C:/Windows/Fonts/arial.ttf", "C:/Windows/Fonts/arialbd.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", "/usr/share/fonts/TTF/DejaVuSans.ttf",
        "/Library/Fonts/Arial.ttf", "/System/Library/Fonts/Supplemental/Arial.ttf", "font.ttf"};
    std::vector<std::string> r = {reg}, b = {bold};
    r.insert(r.end(), fallback.begin(), fallback.end());
    b.insert(b.end(), fallback.begin(), fallback.end());
    regularFont = tryLoad(r);
    boldFont = tryLoad(b);
    if (!boldFont) boldFont = tryLoad(r);
    if (!regularFont) regularFont = tryLoad(b);
}

const sf::Font* UI::font(bool bold)
{
    return bold ? (boldFont ? boldFont.get() : regularFont.get()) : (regularFont ? regularFont.get() : boldFont.get());
}

float UI::textWidth(const std::string& str, unsigned size, bool bold)
{
    const sf::Font* f = font(bold);
    if (!f) return 0.f;
    sf::Text t(*f, str, size);
    return t.getLocalBounds().size.x;
}

void UI::text(sf::RenderTarget& target, const std::string& str, sf::Vector2f pos, unsigned size, sf::Color color,
              Align align, bool bold, sf::Color outline, float outlineWidth)
{
    const sf::Font* f = font(bold);
    if (!f || str.empty()) return;
    sf::Text t(*f, str, size);
    t.setFillColor(color);
    if (outlineWidth > 0.f)
    {
        t.setOutlineColor(outline);
        t.setOutlineThickness(outlineWidth);
    }
    sf::FloatRect b = t.getLocalBounds();
    float x = pos.x;
    if (align == Align::Center) x -= b.size.x / 2.f;
    else if (align == Align::Right) x -= b.size.x;
    t.setPosition(sf::Vector2f(std::round(x - b.position.x), std::round(pos.y)));
    target.draw(t);
}

void UI::textCentered(sf::RenderTarget& target, const std::string& str, sf::Vector2f center, unsigned size, sf::Color color,
                      bool bold, sf::Color outline, float outlineWidth)
{
    const sf::Font* f = font(bold);
    if (!f || str.empty()) return;
    sf::Text t(*f, str, size);
    t.setFillColor(color);
    if (outlineWidth > 0.f)
    {
        t.setOutlineColor(outline);
        t.setOutlineThickness(outlineWidth);
    }
    sf::FloatRect b = t.getLocalBounds();
    t.setOrigin(sf::Vector2f(b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f));
    t.setPosition(sf::Vector2f(std::round(center.x), std::round(center.y)));
    target.draw(t);
}

// Split long text into lines without lambdas or special iterators.
void UI::appendWord(std::vector<std::string>& lines, std::string& line,
                    std::string& word, unsigned size, float maxWidth, bool bold)
{
    if (word.empty()) return;
    std::string trial = word;
    if (!line.empty()) trial = line + " " + word;
    if (!line.empty() && textWidth(trial, size, bold) > maxWidth)
    {
        lines.push_back(line);
        line = word;
    }
    else line = trial;
    word.clear();
}

std::vector<std::string> UI::wrap(const std::string& str, unsigned size, float maxWidth, bool bold)
{
    std::vector<std::string> lines;
    std::string line;
    std::string word;
    for (char ch : str)
    {
        if (ch == ' ')
        {
            appendWord(lines, line, word, size, maxWidth, bold);
        }
        else if (ch == '\n')
        {
            appendWord(lines, line, word, size, maxWidth, bold);
            lines.push_back(line);
            line.clear();
        }
        else word += ch;
    }
    appendWord(lines, line, word, size, maxWidth, bold);
    if (!line.empty()) lines.push_back(line);
    return lines;
}

void UI::roundRect(sf::RenderTarget& target, sf::Vector2f pos, sf::Vector2f size, float radius, sf::Color fill,
                   sf::Color outline, float outlineWidth)
{
    radius = std::min(radius, std::min(size.x, size.y) / 2.f);
    const int seg = 6;
    sf::ConvexShape shape(static_cast<std::size_t>(4 * (seg + 1)));
    const float pi = 3.14159265f;
    const sf::Vector2f centers[4] = {{pos.x + size.x - radius, pos.y + radius},
                                     {pos.x + size.x - radius, pos.y + size.y - radius},
                                     {pos.x + radius, pos.y + size.y - radius},
                                     {pos.x + radius, pos.y + radius}};
    std::size_t index = 0;
    for (int c = 0; c < 4; ++c)
        for (int i = 0; i <= seg; ++i)
        {
            float a = (-90.f + 90.f * static_cast<float>(c) + 90.f * static_cast<float>(i) / seg) * pi / 180.f;
            shape.setPoint(index++, sf::Vector2f(centers[c].x + std::cos(a) * radius, centers[c].y + std::sin(a) * radius));
        }
    shape.setFillColor(fill);
    if (outlineWidth > 0.f)
    {
        shape.setOutlineColor(outline);
        shape.setOutlineThickness(outlineWidth);
    }
    target.draw(shape);
}

void UI::circle(sf::RenderTarget& target, sf::Vector2f center, float radius, sf::Color fill, sf::Color outline, float outlineWidth)
{
    sf::CircleShape c(radius, 32);
    c.setOrigin(sf::Vector2f(radius, radius));
    c.setPosition(center);
    c.setFillColor(fill);
    if (outlineWidth > 0.f)
    {
        c.setOutlineColor(outline);
        c.setOutlineThickness(outlineWidth);
    }
    target.draw(c);
}

void UI::triangle(sf::RenderTarget& target, sf::Vector2f a, sf::Vector2f b, sf::Vector2f c, sf::Color fill)
{
    sf::ConvexShape t(3);
    t.setPoint(0, a);
    t.setPoint(1, b);
    t.setPoint(2, c);
    t.setFillColor(fill);
    target.draw(t);
}

void UI::bar(sf::RenderTarget& target, sf::Vector2f pos, sf::Vector2f size, float fraction, sf::Color fill, sf::Color back)
{
    fraction = std::clamp(fraction, 0.f, 1.f);
    roundRect(target, pos, size, size.y / 2.f, back);
    if (fraction > 0.f)
        roundRect(target, pos, sf::Vector2f(std::max(size.y, size.x * fraction), size.y), size.y / 2.f, fill);
}

sf::Color UI::patienceColor(float f)
{
    if (f > 0.5f) return sf::Color(110, 205, 90);
    if (f > 0.25f) return sf::Color(255, 200, 60);
    return sf::Color(240, 84, 84);
}

void UI::button(sf::RenderTarget& target, const sf::FloatRect& rect, const std::string& label, Btn style, bool hovered,
                bool enabled, unsigned size, const std::string& icon)
{
    sf::Color top, textColor;
    styleColors(enabled ? style : Btn::Gray, top, textColor);
    if (!enabled) textColor = sf::Color(250, 244, 244);
    if (hovered && enabled) top = shade(top, 1.08f);
    sf::Vector2f lift(0.f, hovered && enabled ? -1.f : 0.f);
    // Rounded, gently raised marshmallow button instead of high-contrast black stroke.
    roundRect(target, rect.position + sf::Vector2f(0.f, 4.f), rect.size, rect.size.y * 0.36f, shade(top, 0.85f), sf::Color(167, 105, 88, 125), 1.4f);
    roundRect(target, rect.position + lift, sf::Vector2f(rect.size.x, rect.size.y - 4.f), rect.size.y * 0.36f, top, sf::Color(171, 108, 86), 1.5f);
    float iconSpace = 0.f;
    if (!icon.empty())
    {
        float s = std::min(rect.size.y - 8.f, 30.f);
        float tw = UI::textWidth(label, size);
        float total = s + (label.empty() ? 0.f : 6.f + tw);
        float ix = rect.position.x + (rect.size.x - total) / 2.f;
        Assets::drawFit(target, icon, sf::Vector2f(ix, rect.position.y + (rect.size.y - 3.f - s) / 2.f + lift.y), sf::Vector2f(s, s), false);
        iconSpace = s + 6.f;
        if (!label.empty())
            UI::text(target, label, sf::Vector2f(ix + iconSpace, rect.position.y + (rect.size.y - 3.f) / 2.f - static_cast<float>(size) * 0.72f + lift.y),
                     size, textColor, Align::Left, true);
        return;
    }
    textCentered(target, label, rect.position + sf::Vector2f(rect.size.x / 2.f, (rect.size.y - 3.f) / 2.f + lift.y), size, textColor, true);
}

void UI::pill(sf::RenderTarget& target, const std::string& str, sf::Vector2f center, unsigned size, sf::Color fill,
              sf::Color textColor, const std::string& icon)
{
    float tw = textWidth(str, size);
    float iw = icon.empty() ? 0.f : static_cast<float>(size) + 8.f;
    float w = tw + iw + 24.f;
    float h = static_cast<float>(size) + 14.f;
    sf::Vector2f pos(center.x - w / 2.f, center.y - h / 2.f);
    roundRect(target, pos, sf::Vector2f(w, h), h / 2.f, fill, sf::Color(174, 115, 86), 1.5f);
    float x = pos.x + 12.f;
    if (!icon.empty())
    {
        Assets::drawFit(target, icon, sf::Vector2f(x, center.y - static_cast<float>(size) / 2.f - 1.f),
                        sf::Vector2f(static_cast<float>(size) + 2.f, static_cast<float>(size) + 2.f), false);
        x += iw;
    }
    textCentered(target, str, sf::Vector2f(x + tw / 2.f, center.y), size, textColor, true);
}

sf::FloatRect UI::panelFrame(sf::RenderTarget& target, const sf::FloatRect& rect, const std::string& title, bool hoverClose)
{
    roundRect(target, rect.position + sf::Vector2f(0.f, 7.f), rect.size, 27.f, sf::Color(138, 82, 65, 62));
    roundRect(target, rect, 26.f, sf::Color(255, 224, 216), sf::Color(194, 123, 104), 2.f);
    roundRect(target, rect.position + sf::Vector2f(8.f, 8.f), rect.size - sf::Vector2f(16.f, 16.f), 22.f, sf::Color(255, 247, 236), sf::Color(242, 183, 183), 2.f);
    Assets::drawRect(target, "ui/soft_paper.png", rect.position + sf::Vector2f(16.f, 16.f), rect.size - sf::Vector2f(32.f, 32.f));
    // Small blush border frames the watercolor paper and keeps the panel coherent.
    roundRect(target, rect.position + sf::Vector2f(16.f, 16.f), rect.size - sf::Vector2f(32.f, 32.f), 19.f,
              sf::Color::Transparent, sf::Color(233, 175, 170, 150), 1.f);

    float rw = std::max(248.f, textWidth(title, 28) + 106.f);
    sf::Vector2f rp(rect.position.x + rect.size.x / 2.f - rw / 2.f, rect.position.y - 22.f);
    roundRect(target, rp + sf::Vector2f(0.f, 4.f), sf::Vector2f(rw, 52.f), 23.f, sf::Color(188, 112, 103, 120));
    roundRect(target, rp, sf::Vector2f(rw, 50.f), 23.f, sf::Color(246, 174, 177), sf::Color(171, 103, 85), 2.f);
    textCentered(target, title, rp + sf::Vector2f(rw / 2.f, 25.f), 27, sf::Color(107, 65, 53), true);
    Assets::drawFit(target, "ui/paw.png", rp + sf::Vector2f(18.f, 12.f), sf::Vector2f(24.f, 24.f), false);

    sf::FloatRect close(rect.position + sf::Vector2f(rect.size.x - 54.f, -14.f), sf::Vector2f(44.f, 44.f));
    circle(target, close.position + sf::Vector2f(22.f, 22.f), 21.f, hoverClose ? sf::Color(245, 150, 154) : sf::Color(241, 175, 173), sf::Color(171, 104, 89), 2.f);
    textCentered(target, "X", close.position + sf::Vector2f(22.f, 21.f), 22, sf::Color(115, 70, 61), true);
    return close;
}

void UI::dim(sf::RenderTarget& target, int alpha)
{
    sf::RectangleShape r(sf::Vector2f(Layout::W, Layout::H));
    r.setFillColor(sf::Color(85, 52, 49, static_cast<std::uint8_t>(alpha)));
    target.draw(r);
}

// Shared palette values live in the UI drawing class.
const sf::Color UI::ink(102, 63, 53);
const sf::Color UI::cream(255, 247, 233);
const sf::Color UI::pinkLight(255, 231, 228);
const sf::Color UI::pink(249, 175, 183);
const sf::Color UI::pinkDark(213, 112, 132);
const sf::Color UI::brown(157, 104, 75);
const sf::Color UI::green(148, 199, 113);
const sf::Color UI::gold(255, 209, 113);

// Overload for an existing rectangle rather than separate coordinates.
void UI::roundRect(sf::RenderTarget& target, const sf::FloatRect& rect, float radius,
                   sf::Color fill, sf::Color outline, float outlineWidth)
{
    roundRect(target, rect.position, rect.size, radius, fill, outline, outlineWidth);
}
