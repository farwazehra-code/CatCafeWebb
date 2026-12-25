// Brewing a selected coffee in an available bay.
#include "CoffeeMachine.hpp"
#include "UI.hpp"
#include "Assets.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>

CoffeeMachine::CoffeeMachine(sf::Vector2f pos, sf::Vector2f size)
    : Appliance("COFFEE MACHINE", "coffee_machine", pos, size, sf::Color(80, 95, 120), 3.f, 0.f)
{
    extraBelow = 26.f;
    itemOffset = sf::Vector2f(size.x * 0.5f, size.y * 0.55f);
    itemScale = size.x / 150.f * 0.8f;

    // sprite is 290x400 drawn to fit the box, buttons measured from the artwork (assets/layout.json)
    float k = std::min(size.x / 290.f, size.y / 400.f);
    float x0 = pos.x + (size.x - 290.f * k) / 2.f;
    float y0 = pos.y + size.y - 400.f * k;
    cappuccinoButton = sf::FloatRect(sf::Vector2f(x0 + 56.f * k, y0 + 290.f * k), sf::Vector2f(84.f * k, 46.f * k));
    latteButton = sf::FloatRect(sf::Vector2f(x0 + 154.f * k, y0 + 290.f * k), sf::Vector2f(82.f * k, 46.f * k));

    float chipY = pos.y + size.y + 2.f;
    cappuccinoChip = sf::FloatRect(sf::Vector2f(pos.x - 4.f, chipY), sf::Vector2f(84.f, 22.f));
    latteChip = sf::FloatRect(sf::Vector2f(pos.x + 84.f, chipY), sf::Vector2f(70.f, 22.f));
}

bool CoffeeMachine::autoStart() const
{
    return false;
}

bool CoffeeMachine::accepts(const Food& food) const
{
    return food.canGoInCoffeeMachine();
}

std::string CoffeeMachine::rejectMessage() const
{
    return "The coffee machine only takes empty mugs (or it is busy)";
}

std::string CoffeeMachine::insertionMessage(int bay) const
{
    return "Mug in bay " + std::to_string(bay + 1) + ": press CAPPUCCINO or LATTE";
}

bool CoffeeMachine::pressButton(sf::Vector2f p, std::string& message)
{
    bool cappuccino = cappuccinoButton.contains(p) || cappuccinoChip.contains(p);
    bool latte = latteButton.contains(p) || latteChip.contains(p);
    if (!cappuccino && !latte) return false;

    int bay = waitingBay();
    Food* mug = bay >= 0 ? foodAt(bay) : nullptr;
    if (!mug)
    {
        // Let finished drinks be picked up by clicking the machine button too.
        if (canTake()) return false;
        message = "Put an empty mug in the coffee machine first";
        return true;
    }
    mug->chooseCoffee(cappuccino ? "Cappuccino" : "Latte");
    start(bay);
    message = (cappuccino ? "Brewing Cappuccino" : "Brewing Latte") + std::string(" in bay ") + std::to_string(bay + 1);
    return true;
}

// Draws the current appearance of this object.
void CoffeeMachine::draw(sf::RenderTarget& target, const sf::Font* font) const
{
// Draws the current appearance of this object.
    Appliance::draw(target, font);

    bool ready = waitingBay() >= 0;  // one of the two mugs may be waiting
    float pulse = 0.5f + 0.5f * std::sin(clock * 6.f);
    drawChip(target, cappuccinoChip, "CAPPUCCINO", sf::Color(58, 36, 34),
             sf::Color::White, ready, pulse);
    drawChip(target, latteChip, "LATTE", sf::Color(255, 250, 244),
             UI::ink, ready, pulse);
}

// Draw one coffee choice button; both call the same ordinary function.
void CoffeeMachine::drawChip(sf::RenderTarget& target, const sf::FloatRect& rect,
                             const std::string& text, sf::Color fill,
                             sf::Color textColor, bool ready, float pulse) const
{
    bool hover = rect.contains(pointer);
    if (ready)
    {
        UI::roundRect(target, rect.position - sf::Vector2f(3.f, 3.f),
                      rect.size + sf::Vector2f(6.f, 6.f), 13.f,
                      sf::Color(255, 255, 255,
                                static_cast<std::uint8_t>(70 + 90 * pulse)));
    }
    if (hover)
    {
        fill = sf::Color(std::min(255, static_cast<int>(fill.r) + 25),
                         std::min(255, static_cast<int>(fill.g) + 25),
                         std::min(255, static_cast<int>(fill.b) + 25));
    }
    UI::roundRect(target, rect, 10.f, fill, UI::ink, 2.f);
    UI::textCentered(target, text, rect.position + rect.size / 2.f, 12, textColor);
}
