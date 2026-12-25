// Six places to store food between cooking and serving.
#include "HoldingShelf.hpp"
#include "Layout.hpp"
#include "UI.hpp"
#include <algorithm>

ShelfSpace::ShelfSpace() : area({0.f, 0.f}, {0.f, 0.f}) {}
void ShelfSpace::setArea(sf::FloatRect newArea) { area = newArea; }
bool ShelfSpace::contains(sf::Vector2f point) const { return area.contains(point); }

// A hand either stores, retrieves, or combines a straw with lemonade.
std::string ShelfSpace::handleClick(std::unique_ptr<Food>& hand)
{
    if (hand && item)
    {
        if (hand->isStraw() && item->canTakeStraw())
        {
            item->addStraw();
            hand.reset();
            return "Straw added - the lemonade is ready to serve!";
        }
        return "That shelf spot is taken";
    }
    if (hand)
    {
        item = std::move(hand);
        return "Parked on the shelf";
    }
    if (item)
    {
        hand = std::move(item);
        return "Picked up " + hand->status();
    }
    return "";
}
// Draws the current appearance of this object.
void ShelfSpace::draw(sf::RenderTarget& target, sf::Vector2f pointer) const
{
    if (area.contains(pointer))
        UI::roundRect(target, area, 10.f, sf::Color(255, 251, 237, 90),
                      sf::Color(150, 92, 64, 150), 2.f);
    if (!item) return;
    sf::Vector2f size = item->bounds(sf::Vector2f(0.f, 0.f)).size;
    float scale = std::min(1.f, std::min((area.size.x - 8.f) / size.x,
                                        (area.size.y - 8.f) / size.y));
    item->draw(target, area.position + area.size / 2.f, scale);
}
// Clears the stored content so a restart is clean.
void ShelfSpace::reset() { item.reset(); }

HoldingShelf::HoldingShelf()
{
    for (int i = 0; i < 6; i++) spaces[i].setArea(Layout::shelfSlot(i));
}
bool HoldingShelf::contains(sf::Vector2f point) const
{
    for (const ShelfSpace& space : spaces)
        if (space.contains(point)) return true;
    return false;
}
// Handles a click without exposing the stored objects.
std::string HoldingShelf::handleClick(sf::Vector2f point, std::unique_ptr<Food>& hand)
{
    for (ShelfSpace& space : spaces)
        if (space.contains(point)) return space.handleClick(hand);
    return "";
}
// Draws the current appearance of this object.
void HoldingShelf::draw(sf::RenderTarget& target, sf::Vector2f pointer) const
{
    sf::FloatRect first = Layout::shelfSlot(0);
    sf::FloatRect last = Layout::shelfSlot(5);
    sf::Vector2f position(first.position.x - 6.f, first.position.y - 6.f);
    sf::Vector2f size(last.position.x + last.size.x + 6.f - position.x,
                      last.position.y + last.size.y + 6.f - position.y);
    float width = UI::textWidth("HOLDING SHELF", 12) + 20.f;
    sf::Vector2f tag(position.x + (size.x - width) / 2.f,
                     position.y + size.y + 4.f);
    UI::roundRect(target, tag, sf::Vector2f(width, 20.f), 10.f,
                  sf::Color(255, 247, 240), UI::ink, 2.f);
    UI::textCentered(target, "HOLDING SHELF",
                     tag + sf::Vector2f(width / 2.f, 10.f), 12, UI::ink);
    for (const ShelfSpace& space : spaces) space.draw(target, pointer);
}
// Clears the stored content so a restart is clean.
void HoldingShelf::reset()
{
    for (ShelfSpace& space : spaces) space.reset();
}
