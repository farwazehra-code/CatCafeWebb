// Raw, fried and burnt patty states.
#include "Patty.hpp"

Patty::Patty()
    : Food("Patty", sf::Color(170, 105, 60), sf::Vector2f(80.f, 43.f), 80.f), cooked(false), burnt(false)
{
}

bool Patty::canGoInFryer() const
{
    return !cooked;
}

bool Patty::isReady() const
{
    return cooked && !burnt;
}

bool Patty::isBurnt() const
{
    return burnt;
}

void Patty::cook()
{
    cooked = true;
    color = sf::Color(105, 55, 25);
}

void Patty::burn()
{
    burnt = true;
    color = sf::Color(15, 15, 15);
}

std::string Patty::status() const
{
    if (burnt) return "Burnt Patty";
    return cooked ? "Fried Patty" : "Raw Patty";
}

std::string Patty::spriteName() const
{
    if (burnt) return "patty_burnt";
    return cooked ? "patty_fried" : "patty_raw";
}
