#pragma once
#include <SFML/Graphics.hpp>

// Screen coordinates are kept in one class.  The logical game area is 1280 x 720.
class Layout
{
public:
    static constexpr float W = 1280.f;
    static constexpr float H = 720.f;
    static constexpr float hudH = 54.f;
    static constexpr float wallY = 54.f;
    static constexpr float floorY = 196.f;
    static constexpr float counterY = 336.f;
    static constexpr float kitchenY = 336.f;
    static constexpr float navY = 650.f;
    static constexpr float doorX = 8.f;
    static constexpr float doorY = 118.f;
    static constexpr float entryX = 95.f;
    static constexpr float feetY = 328.f;
    static constexpr int queueSlots = 5;
    static constexpr int tableCount = 3;
    static constexpr int seatCount = 6;
    static constexpr float tableTopY = 262.f;
    static constexpr float seatFeetY = 322.f;
    static constexpr float seatDX = 68.f;
    static constexpr int shelfSlots = 6;

    static const sf::Vector2f baristaFeet;
    static const sf::FloatRect binRect;
    static const sf::Vector2f fryerPos;
    static const sf::Vector2f fryerSize;
    static const sf::Vector2f microPos;
    static const sf::Vector2f microSize;
    static const sf::FloatRect plateRect;
    static const sf::Vector2f coffeePos;
    static const sf::Vector2f coffeeSize;
    static const sf::Vector2f lemonPos;
    static const sf::Vector2f lemonSize;

    static float queueX(int index);
    static float tableX(int table);
    static float seatX(int seat);
    static sf::FloatRect pantryRect(int index);
    static sf::FloatRect shelfSlot(int index);
};
