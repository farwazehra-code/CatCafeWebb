// Lemonade filling and straw attachment.
#include "Glass.hpp"

Glass::Glass()
    : Food("Glass", sf::Color(200, 235, 245), sf::Vector2f(56.f, 92.f), 66.f), filled(false), hasStraw(false)
{
}

bool Glass::canGoInLemonadeMachine() const
{
    return !filled;
}

bool Glass::isReady() const
{
    return filled;
}

bool Glass::canTakeStraw() const
{
    return filled && !hasStraw;
}

void Glass::addStraw()
{
    if (filled) hasStraw = true;
}

void Glass::cook()
{
    filled = true;
}

ItemKind Glass::orderKind() const
{
    return (filled && hasStraw) ? ItemKind::Lemonade : ItemKind::None;
}

std::string Glass::spriteName() const
{
    if (!filled) return "glass_empty";
    return hasStraw ? "glass_lemonade_straw" : "glass_lemonade";
}

std::string Glass::status() const
{
    if (!filled) return "Empty Glass";
    return hasStraw ? "Lemonade" : "Lemonade (needs a straw)";
}
