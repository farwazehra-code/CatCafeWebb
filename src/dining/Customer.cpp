// Movement and animation state for one customer.
#include "Customer.hpp"
#include <algorithm>
#include <cmath>

std::string Customer::mood() const
{
    if (happy) return "happy";
    if (angry || (state != CState::Eating && state != CState::Leaving && fraction() < 0.28f)) return "upset";
    return "neutral";
}

std::string Customer::sprite() const
{
    if (state == CState::Leaving && angry)
    {
        return "chars/cust_" + std::to_string(look) + "_angry.png";
    }
    if (state == CState::Eating)
    {
        return "chars/cust_" + std::to_string(look) + "_eating_seated.png";
    }
    if (state == CState::Waiting && hasSeatedCat)
    {
        int frame = static_cast<int>(petTimer / 0.45f) % 2;
        return "chars/cust_" + std::to_string(look) + "_pet" + std::to_string(frame) + "_seated.png";
    }
    if (isSeated())
    {
        return "chars/cust_" + std::to_string(look) + "_seated.png";
    }
    return "chars/cust_" + std::to_string(look) + "_" + mood() + ".png";
}

sf::FloatRect Customer::hitbox() const
{
    // Sitting characters are shorter, so their clickable area follows the chair.
    if (isSeated())
        return sf::FloatRect(sf::Vector2f(pos.x - 47.f, pos.y - 140.f), sf::Vector2f(94.f, 140.f));
    return sf::FloatRect(sf::Vector2f(pos.x - 40.f, pos.y - 150.f), sf::Vector2f(80.f, 150.f));
}

void Customer::walkTowardTarget(float dt)
{
    sf::Vector2f d = target - pos;
    float len = std::sqrt(d.x * d.x + d.y * d.y);
    float speed = 150.f;
    // Smooth deceleration as the customer approaches their chair to sit down
    if (state == CState::ToSeat && len < 24.f)
    {
        float factor = std::max(0.55f, len / 24.f);
        speed *= factor;
    }
    moving = len > 1.f;
    if (len <= speed * dt)
    {
        pos = target;
        moving = false;
        return;
    }
    pos += d / len * speed * dt;
}

float Customer::fraction() const
{
    if (maxPatience <= 0.f) return 0.f;
    return patience / maxPatience;
}
bool Customer::isSeated() const
{
    return state == CState::Waiting || state == CState::Eating;
}
