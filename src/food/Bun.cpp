// A bun used during burger assembly.
#include "Bun.hpp"

Bun::Bun()
    : Food("Bun", sf::Color(255, 220, 40), sf::Vector2f(80.f, 63.f), 80.f)
{
}

std::string Bun::spriteName() const
{
    return "bun";
}
