// Shared behavior for all foods.
#include "Food.hpp"
#include "Assets.hpp"

Food::Food(const std::string& name, sf::Color color, sf::Vector2f size, float spriteWidth)
    : name(name), color(color), size(size), spriteWidth(spriteWidth)
{
}

Food::~Food() {}

const std::string& Food::getName() const
{
    return name;
}

sf::FloatRect Food::bounds(sf::Vector2f center) const
{
    return sf::FloatRect(sf::Vector2f(center.x - size.x / 2.f, center.y - size.y / 2.f), size);
}

bool Food::drawSprite(sf::RenderTarget& target, sf::Vector2f center, float scale) const
{
    std::string sprite = spriteName();
    if (sprite.empty()) return false;
    return Assets::drawCentered(target, "sprites/" + sprite + ".png", center, spriteWidth * scale);
}

// Draws the current appearance of this object.
void Food::draw(sf::RenderTarget& target, sf::Vector2f center, float scale) const
{
    if (drawSprite(target, center, scale)) return;
    sf::Vector2f scaled(size.x * scale, size.y * scale);
    sf::RectangleShape shape(scaled);
    shape.setOrigin(sf::Vector2f(scaled.x / 2.f, scaled.y / 2.f));
    shape.setPosition(center);
    shape.setFillColor(color);
    shape.setOutlineThickness(2.f);
    shape.setOutlineColor(sf::Color(60, 60, 60));
    target.draw(shape);
}

bool Food::canGoInFryer() const
{
    return false;
}

bool Food::canGoInMicrowave() const
{
    return false;
}

bool Food::canGoInCoffeeMachine() const
{
    return false;
}

bool Food::canGoInLemonadeMachine() const
{
    return false;
}

bool Food::isStraw() const
{
    return false;
}

bool Food::canTakeStraw() const
{
    return false;
}

void Food::addStraw() {}

ItemKind Food::orderKind() const
{
    return ItemKind::None;
}

bool Food::isReady() const
{
    return true;
}

bool Food::isBurnt() const
{
    return false;
}

void Food::cook() {}

bool Food::chooseCoffee(const std::string&) { return false; }

void Food::burn() {}

std::string Food::status() const
{
    return name;
}
