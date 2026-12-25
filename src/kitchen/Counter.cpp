// Burger assembly plate and access to the holding shelf.
#include "Counter.hpp"
#include "Assets.hpp"
#include "Layout.hpp"
#include "UI.hpp"
#include <algorithm>

Counter::Counter() : plate(Layout::plateRect), burger(std::make_unique<Burger>())
{
}

// Clears the stored content so a restart is clean.
void Counter::reset()
{
    burger = std::make_unique<Burger>();
    shelf.reset();
}

bool Counter::contains(sf::Vector2f point) const
{
    return plate.contains(point) || shelf.contains(point);
}

// Handles a click without exposing the stored objects.
std::string Counter::handleClick(sf::Vector2f point, std::unique_ptr<Food>& hand)
{
    if (plate.contains(point)) return clickPlate(hand);
    return shelf.handleClick(point, hand);
}

std::string Counter::placeOnPlate(std::unique_ptr<Food>& hand)
{
    if (hand->getName() == "Bun")
    {
        if (burger->getBunCount() >= 2) return "The plate already has 2 buns";
        burger->addBun();
        hand.reset();
        return burger->isComplete() ? "Burger complete! Click the plate to pick it up" : "Bun added";
    }
    if (hand->getName() == "Patty")
    {
        if (hand->isBurnt()) return "That patty is burnt - bin it (right click or the bin)";
        if (!hand->isReady()) return "Fry the patty first";
        if (burger->getHasPatty()) return "The plate already has a patty";
        burger->addPatty();
        hand.reset();
        return burger->isComplete() ? "Burger complete! Click the plate to pick it up" : "Fried patty added";
    }
    return "Only buns and fried patties go on the burger plate";
}

std::string Counter::clickPlate(std::unique_ptr<Food>& hand)
{
    if (hand) return placeOnPlate(hand);
    if (burger->isComplete())
    {
        hand = std::move(burger);
        burger = std::make_unique<Burger>();
        return "Picked up a Burger - bring it to the customer!";
    }
    if (burger->getBunCount() == 0 && !burger->getHasPatty()) return "Put 2 buns and a fried patty here to build a burger";
    return "The burger still needs " + std::string(burger->getBunCount() < 2 ? std::to_string(2 - burger->getBunCount()) + " bun(s)" : "") +
           (burger->getBunCount() < 2 && !burger->getHasPatty() ? " and " : "") + (burger->getHasPatty() ? "" : "a fried patty");
}

// Draws the current appearance of this object.
void Counter::draw(sf::RenderTarget& target, const sf::Font*, sf::Vector2f pointer) const
{
    // burger plate
    if (plate.contains(pointer)) UI::roundRect(target, plate.position - sf::Vector2f(3.f, 3.f), plate.size + sf::Vector2f(6.f, 6.f), 16.f, sf::Color(255, 255, 255, 110), sf::Color::White, 2.f);
    Assets::drawFit(target, "sprites/plate.png", plate.position + sf::Vector2f(0.f, 22.f), sf::Vector2f(plate.size.x, plate.size.y - 22.f), false);
    burger->draw(target, plate.position + sf::Vector2f(plate.size.x / 2.f, plate.size.y / 2.f + 20.f), 1.f);

    sf::Vector2f c(plate.position.x + plate.size.x / 2.f, plate.position.y + 8.f);
    if (burger->isComplete())
        UI::pill(target, "Burger ready - click to take!", c, 12, sf::Color(130, 215, 100), UI::ink);
    else if (burger->getBunCount() > 0 || burger->getHasPatty())
        UI::pill(target, "Bun " + std::to_string(burger->getBunCount()) + "/2   Patty " + std::to_string(burger->getHasPatty() ? 1 : 0) + "/1", c, 12,
                 sf::Color(255, 247, 240), UI::ink);

    float tw = UI::textWidth("BURGER PLATE", 12) + 20.f;
    sf::Vector2f tag(plate.position.x + (plate.size.x - tw) / 2.f, plate.position.y + plate.size.y + 2.f);
    UI::roundRect(target, tag, sf::Vector2f(tw, 20.f), 10.f, sf::Color(255, 247, 240), UI::ink, 2.f);
    UI::textCentered(target, "BURGER PLATE", tag + sf::Vector2f(tw / 2.f, 10.f), 12, UI::ink);

    // The shelf draws only its contents; the wooden cubbies are background art.
    shelf.draw(target, pointer);
}
