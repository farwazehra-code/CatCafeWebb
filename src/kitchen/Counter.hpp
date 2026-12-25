#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <vector>
#include "Food.hpp"
#include "Burger.hpp"
#include "HoldingShelf.hpp"

// The prep area of the kitchen: a plate to assemble burgers on and a holding shelf
// where you can park finished dishes while you cook something else.
class Counter
{
private:
    sf::FloatRect plate;
    std::unique_ptr<Burger> burger;
    HoldingShelf shelf;

    std::string placeOnPlate(std::unique_ptr<Food>& hand);
    std::string clickPlate(std::unique_ptr<Food>& hand);

public:
    Counter();
    void reset();
    bool contains(sf::Vector2f p) const;
    std::string handleClick(sf::Vector2f p, std::unique_ptr<Food>& hand);
    void draw(sf::RenderTarget& target, const sf::Font* font, sf::Vector2f pointer) const;
};
