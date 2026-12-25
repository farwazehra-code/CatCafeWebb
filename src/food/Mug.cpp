// Coffee selection and brewing state.
#include "Mug.hpp"

Mug::Mug()
    : Food("Mug", sf::Color(220, 30, 40), sf::Vector2f(70.f, 67.f), 70.f), brewed(false)
{
}

bool Mug::canGoInCoffeeMachine() const
{
    return !brewed;
}

bool Mug::isReady() const
{
    return brewed;
}

ItemKind Mug::orderKind() const
{
    if (!brewed) return ItemKind::None;
    return drink == "Cappuccino" ? ItemKind::Cappuccino : ItemKind::Latte;
}

bool Mug::chooseCoffee(const std::string& drinkName)
{
    selectDrink(drinkName);
    return true;
}

void Mug::selectDrink(const std::string& drinkName)
{
    chosen = drinkName;
}

void Mug::cook()
{
    if (chosen.empty()) return;
    drink = chosen;
    brewed = true;
}

std::string Mug::spriteName() const
{
    if (!brewed) return "mug_empty";
    return drink == "Cappuccino" ? "mug_cappuccino" : "mug_latte";
}

std::string Mug::status() const
{
    return brewed ? drink : "Empty Mug";
}
