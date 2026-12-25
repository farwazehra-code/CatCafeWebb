#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include "Food.hpp"

// Each shelf space is an object with a location and at most one food item.
class ShelfSpace
{
private:
    sf::FloatRect area;
    std::unique_ptr<Food> item;

public:
    ShelfSpace();
    void setArea(sf::FloatRect newArea);
    bool contains(sf::Vector2f point) const;
    std::string handleClick(std::unique_ptr<Food>& hand);
    void draw(sf::RenderTarget& target, sf::Vector2f pointer) const;
    void reset();
};

// The six spaces form one holding shelf.
class HoldingShelf
{
private:
    ShelfSpace spaces[6];

public:
    HoldingShelf();
    bool contains(sf::Vector2f point) const;
    std::string handleClick(sf::Vector2f point, std::unique_ptr<Food>& hand);
    void draw(sf::RenderTarget& target, sf::Vector2f pointer) const;
    void reset();
};
