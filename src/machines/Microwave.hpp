#pragma once
#include "Appliance.hpp"

class Microwave : public Appliance
{
public:
    Microwave(sf::Vector2f pos, sf::Vector2f size);
    bool accepts(const Food& food) const override;
    std::string rejectMessage() const override;
};
