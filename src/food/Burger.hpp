#pragma once
#include "Food.hpp"

class Burger : public Food
{
protected:
    std::string spriteName() const override;

private:
    int bunCount;
    bool hasPatty;

public:
    Burger();
    int getBunCount() const;
    bool getHasPatty() const;
    void addBun();
    void addPatty();
    bool isComplete() const;
    bool isReady() const override;
    ItemKind orderKind() const override;
    void draw(sf::RenderTarget& target, sf::Vector2f center, float scale) const override;
    std::string status() const override;
};
