// Bun and patty assembly rules for burgers.
#include "Burger.hpp"
#include "Bun.hpp"
#include "Patty.hpp"

Burger::Burger()
    : Food("Burger", sf::Color(255, 220, 40), sf::Vector2f(100.f, 104.f), 100.f), bunCount(0), hasPatty(false)
{
}

int Burger::getBunCount() const
{
    return bunCount;
}

bool Burger::getHasPatty() const
{
    return hasPatty;
}

void Burger::addBun()
{
    if (bunCount < 2) bunCount++;
}

void Burger::addPatty()
{
    hasPatty = true;
}

bool Burger::isComplete() const
{
    return bunCount == 2 && hasPatty;
}

bool Burger::isReady() const
{
    return isComplete();
}

ItemKind Burger::orderKind() const
{
    return isComplete() ? ItemKind::Burger : ItemKind::None;
}

std::string Burger::spriteName() const
{
    return "burger";
}

// Draws the current appearance of this object.
void Burger::draw(sf::RenderTarget& target, sf::Vector2f center, float scale) const
{
    if (isComplete() && drawSprite(target, center, scale)) return;
    Bun bun;
    Patty patty;
    patty.cook();
    if (bunCount >= 1) bun.draw(target, sf::Vector2f(center.x - 90.f * scale, center.y), scale);
    if (hasPatty) patty.draw(target, center, scale);
    if (bunCount >= 2) bun.draw(target, sf::Vector2f(center.x + 90.f * scale, center.y), scale);
}

std::string Burger::status() const
{
    return isComplete() ? "Burger complete" : "Burger in progress";
}
