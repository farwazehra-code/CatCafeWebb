#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "Orders.hpp"

class Food
{
protected:
    std::string name;
    sf::Color color;
    sf::Vector2f size;
    float spriteWidth;

    virtual std::string spriteName() const = 0;
    bool drawSprite(sf::RenderTarget& target, sf::Vector2f center, float scale) const;

public:
    Food(const std::string& name, sf::Color color, sf::Vector2f size, float spriteWidth);
    virtual ~Food();

    const std::string& getName() const;
    sf::FloatRect bounds(sf::Vector2f center) const;
    virtual void draw(sf::RenderTarget& target, sf::Vector2f center, float scale) const;
    virtual bool canGoInFryer() const;
    virtual bool canGoInMicrowave() const;
    virtual bool canGoInCoffeeMachine() const;
    virtual bool canGoInLemonadeMachine() const;
    virtual bool isStraw() const;
    virtual bool canTakeStraw() const;
    virtual void addStraw();
    // What this item counts as when handed to a customer (None = not a finished dish).
    virtual ItemKind orderKind() const;
    virtual bool isReady() const;
    virtual bool isBurnt() const;
    virtual void cook();
    virtual bool chooseCoffee(const std::string& drink);
    virtual void burn();
    virtual std::string status() const;
};
