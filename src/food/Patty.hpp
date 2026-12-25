#pragma once
#include "Food.hpp"

class Patty : public Food
{
private:
    bool cooked;
    bool burnt;

protected:
    std::string spriteName() const override;

public:
    Patty();
    bool canGoInFryer() const override;
    bool isReady() const override;
    bool isBurnt() const override;
    void cook() override;
    void burn() override;
    std::string status() const override;
};
