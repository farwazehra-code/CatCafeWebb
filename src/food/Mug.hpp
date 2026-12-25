#pragma once
#include "Food.hpp"

class Mug : public Food
{
protected:
    std::string spriteName() const override;

private:
    std::string chosen;
    std::string drink;
    bool brewed;

public:
    Mug();
    bool canGoInCoffeeMachine() const override;
    bool isReady() const override;
    ItemKind orderKind() const override;
    void selectDrink(const std::string& drinkName);
    bool chooseCoffee(const std::string& drinkName) override;
    void cook() override;
    std::string status() const override;
};
