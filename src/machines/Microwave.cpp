// Heating cookies and managing their burn timer.
#include "Microwave.hpp"

Microwave::Microwave(sf::Vector2f pos, sf::Vector2f size)
    : Appliance("MICROWAVE", "microwave", pos, size, sf::Color(190, 40, 110), 3.f, 5.f) // 3 s to heat; 5 s after ready before burning
{
    itemOffset = sf::Vector2f(size.x * 0.41f, size.y * 0.54f);
    itemScale = size.x / 150.f * 0.85f;
}

bool Microwave::accepts(const Food& food) const
{
    return food.canGoInMicrowave();
}

std::string Microwave::rejectMessage() const
{
    return "The microwave only takes cookies that are not heated yet (or it is busy)";
}
