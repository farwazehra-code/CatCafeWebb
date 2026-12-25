#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include "Food.hpp"

class PantryBox
{
private:
    sf::FloatRect rect;
    std::string itemName;
    std::string label;
    std::unique_ptr<Food> sample;

public:
    PantryBox(const std::string& itemName, const std::string& label, sf::FloatRect rect);
    bool contains(sf::Vector2f p) const;
    const sf::FloatRect& bounds() const;
    const std::string& getLabel() const;
    std::unique_ptr<Food> spawn() const;
    void reset();
    void draw(sf::RenderTarget& target, const sf::Font* font, bool hovered = false) const;
};
