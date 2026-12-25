// Ingredient trays that create fresh food objects.
#include "PantryBox.hpp"
#include "Assets.hpp"
#include "UI.hpp"
#include "FoodFactory.hpp"
#include <algorithm>

PantryBox::PantryBox(const std::string& itemName, const std::string& label, sf::FloatRect rect)
    : rect(rect), itemName(itemName), label(label)
{
    sample = spawn();
}

// The pantry always has fresh ingredients and a clean display sample.
void PantryBox::reset()
{
    sample = FoodFactory::create(itemName);
}

bool PantryBox::contains(sf::Vector2f p) const
{
    return rect.contains(p);
}

const sf::FloatRect& PantryBox::bounds() const
{
    return rect;
}

const std::string& PantryBox::getLabel() const
{
    return label;
}

// Creates a new ingredient using FoodFactory.
std::unique_ptr<Food> PantryBox::spawn() const
{
    return FoodFactory::create(itemName);
}

// Draws the current appearance of this object.
void PantryBox::draw(sf::RenderTarget& target, const sf::Font*, bool hovered) const
{
    sf::Vector2f pos = rect.position;
    sf::Vector2f size = rect.size;

    // wooden tray with the item sitting on it, name tag underneath
    sf::FloatRect tray(pos + sf::Vector2f(0.f, 40.f), sf::Vector2f(size.x, 36.f));
    if (hovered) UI::roundRect(target, pos - sf::Vector2f(3.f, 3.f), size + sf::Vector2f(6.f, 6.f), 14.f, sf::Color(255, 255, 255, 120), sf::Color::White, 2.f);
    Assets::drawFit(target, "sprites/board.png", tray.position, tray.size, true);

    float itemHeight = sample->bounds(sf::Vector2f(0.f, 0.f)).size.y;
    float scale = std::min(1.f, 62.f / itemHeight);
    float trayTop = tray.position.y + 8.f;
    sample->draw(target, sf::Vector2f(pos.x + size.x / 2.f, trayTop + 4.f - itemHeight * scale / 2.f), scale);

    float tw = UI::textWidth(label, 13) + 16.f;
    sf::Vector2f tagPos(pos.x + (size.x - tw) / 2.f, pos.y + size.y - 22.f);
    UI::roundRect(target, tagPos, sf::Vector2f(tw, 20.f), 10.f, sf::Color(255, 247, 240), UI::ink, 2.f);
    UI::textCentered(target, label, tagPos + sf::Vector2f(tw / 2.f, 10.f), 13, UI::ink);
}
