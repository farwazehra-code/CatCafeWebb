// Coordinates shared by the artwork and mouse hitboxes.
#include "Layout.hpp"

// Logical coordinates match the painted artwork and mouse hit boxes.
const sf::Vector2f Layout::baristaFeet(88.f, 548.f);
const sf::FloatRect Layout::binRect({46.f, 480.f}, {56.f, 62.f});
const sf::Vector2f Layout::fryerPos(150.f, 429.f);
const sf::Vector2f Layout::fryerSize(140.f, 104.f);
const sf::Vector2f Layout::microPos(310.f, 429.f);
const sf::Vector2f Layout::microSize(140.f, 104.f);
const sf::FloatRect Layout::plateRect({495.f, 422.f}, {205.f, 113.f});
const sf::Vector2f Layout::coffeePos(798.f, 344.f);
const sf::Vector2f Layout::coffeeSize(150.f, 171.f);
const sf::Vector2f Layout::lemonPos(944.f, 344.f);
const sf::Vector2f Layout::lemonSize(150.f, 171.f);

float Layout::queueX(int index)
{
    return 480.f - 95.f * static_cast<float>(index);
}
float Layout::tableX(int table)
{
    return 640.f + 230.f * static_cast<float>(table);
}
float Layout::seatX(int seat)
{
    if (seat % 2 == 0) return tableX(seat / 2) - seatDX;
    return tableX(seat / 2) + seatDX;
}
sf::FloatRect Layout::pantryRect(int index)
{
    return sf::FloatRect({144.f + 104.f * static_cast<float>(index), 327.f}, {96.f, 100.f});
}
sf::FloatRect Layout::shelfSlot(int index)
{
    return sf::FloatRect({1096.f + 64.f * static_cast<float>(index % 2),
                          358.f + 60.f * static_cast<float>(index / 2)}, {58.f, 56.f});
}
