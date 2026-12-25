// Pouring lemonade into one or two glasses.
#include "LemonadeMachine.hpp"
#include "UI.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>

LemonadeMachine::LemonadeMachine(sf::Vector2f pos, sf::Vector2f size)
    : Appliance("LEMONADE MACHINE", "lemonade_machine", pos, size, sf::Color(255, 214, 70), 3.f, 0.f)
{
    extraBelow = 26.f;
    itemOffset = sf::Vector2f(size.x * 0.5f, size.y * 0.57f);
    itemScale = size.x / 150.f * 0.66f;

    float k = std::min(size.x / 290.f, size.y / 400.f);
    float x0 = pos.x + (size.x - 290.f * k) / 2.f;
    float y0 = pos.y + size.y - 400.f * k;
    pourButton = sf::FloatRect(sf::Vector2f(x0 + 122.f * k, y0 + 306.f * k), sf::Vector2f(46.f * k, 46.f * k));
    pourChip = sf::FloatRect(sf::Vector2f(pos.x + 4.f, pos.y + size.y + 2.f), sf::Vector2f(size.x - 8.f, 22.f));
}

bool LemonadeMachine::autoStart() const
{
    return false;
}

bool LemonadeMachine::accepts(const Food& food) const
{
    return food.canGoInLemonadeMachine();
}

std::string LemonadeMachine::rejectMessage() const
{
    return "The lemonade machine only takes empty glasses (or it is busy)";
}

std::string LemonadeMachine::insertionMessage(int bay) const
{
    return "Glass in bay " + std::to_string(bay + 1) + ": press POUR LEMONADE";
}

bool LemonadeMachine::pressButton(sf::Vector2f p, std::string& message)
{
    if (!pourButton.contains(p) && !pourChip.contains(p)) return false;
    int bay = waitingBay();
    Food* glass = bay >= 0 ? foodAt(bay) : nullptr;
    if (!glass)
    {
        // Let finished drinks be picked up by clicking the machine button too.
        if (canTake()) return false;
        message = "Put an empty glass under the spout first";
        return true;
    }
    start(bay);
    message = "Pouring lemonade in bay " + std::to_string(bay + 1) + "...";
    return true;
}

// Draws the current appearance of this object.
void LemonadeMachine::draw(sf::RenderTarget& target, const sf::Font* font) const
{
// Draws the current appearance of this object.
    Appliance::draw(target, font);
    bool ready = waitingBay() >= 0;
    bool needsStraw = false;
    for (int i = 0; i < capacity(); ++i)
        if (foodAt(i) && foodAt(i)->canTakeStraw()) needsStraw = true;
    float pulse = 0.5f + 0.5f * std::sin(clock * 6.f);
    bool hover = pourChip.contains(pointer);
    if (ready)
        UI::roundRect(target, pourChip.position - sf::Vector2f(3.f, 3.f), pourChip.size + sf::Vector2f(6.f, 6.f), 13.f,
                      sf::Color(255, 255, 255, static_cast<std::uint8_t>(70 + 90 * pulse)));
    sf::Color fill = hover ? sf::Color(255, 226, 90) : sf::Color(255, 210, 60);
    UI::roundRect(target, pourChip, 10.f, fill, UI::ink, 2.f);
    UI::textCentered(target, "POUR LEMONADE", pourChip.position + pourChip.size / 2.f, 12, UI::ink);
    if (needsStraw)
        UI::pill(target, "Add a straw!", sf::Vector2f(box.getPosition().x + box.getSize().x / 2.f, box.getPosition().y + box.getSize().y - 34.f), 12,
                 sf::Color(255, 190, 215), UI::ink);
}
