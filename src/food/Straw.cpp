// Straws used to finish lemonade.
#include "Straw.hpp"

Straw::Straw()
    : Food("Straw", sf::Color(255, 150, 190), sf::Vector2f(46.f, 46.f), 50.f)
{
}

bool Straw::isStraw() const
{
    return true;
}

std::string Straw::spriteName() const
{
    return "straw";
}
