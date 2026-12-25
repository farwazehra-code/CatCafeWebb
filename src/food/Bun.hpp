#pragma once
#include "Food.hpp"

class Bun : public Food
{
protected:
    std::string spriteName() const override;

public:
    Bun();
};
