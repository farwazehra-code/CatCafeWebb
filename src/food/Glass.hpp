#pragma once
#include "Food.hpp"

// Empty glass -> (Lemonade Machine) -> glass of lemonade -> (add a Straw) -> servable Lemonade.
class Glass : public Food
{
private:
    bool filled;
    bool hasStraw;

protected:
    std::string spriteName() const override;

public:
    Glass();
    bool canGoInLemonadeMachine() const override;
    bool isReady() const override;
    bool canTakeStraw() const override;
    void addStraw() override;
    void cook() override;
    ItemKind orderKind() const override;
    std::string status() const override;
};
