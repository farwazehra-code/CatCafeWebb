#pragma once
#include "Food.hpp"

class Straw : public Food
{
protected:
    std::string spriteName() const override;

public:
    Straw();
    bool isStraw() const override;
};
