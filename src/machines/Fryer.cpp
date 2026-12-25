// Frying patties in one or two independent bays.
#include "Fryer.hpp"

Fryer::Fryer(sf::Vector2f pos, sf::Vector2f size)
    : Appliance("FRYER", "fryer", pos, size, sf::Color(140, 60, 200), 4.f, 6.f) // 4 s to cook; 6 s after ready before burning
{
    itemOffset = sf::Vector2f(size.x * 0.5f, size.y * 0.4f);
    itemScale = size.x / 150.f * 0.8f;
}

bool Fryer::accepts(const Food& food) const
{
    return food.canGoInFryer();
}

std::string Fryer::rejectMessage() const
{
    return "The fryer only takes raw patties (or it is busy)";
}
