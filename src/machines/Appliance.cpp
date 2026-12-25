// Shared two-bay cooking timers and item ownership.
#include "Appliance.hpp"
#include "Assets.hpp"
#include "UI.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>

Appliance::Appliance(const std::string& name, const std::string& image, sf::Vector2f pos,
                     sf::Vector2f size, sf::Color color, float seconds, float grace)
    : label(name), sprite(image), itemOffset(size.x / 2.f, size.y * 0.42f),
      itemScale(size.x / 150.f), duration(seconds), burnTime(grace), speed(1.f),
      burnMultiplier(1.f), extraBelow(0.f), clock(0.f), glow(false),
      pointer(-100.f, -100.f), unlockedCapacity(1), selectedBay(0)
{
    box.setPosition(pos);
    box.setSize(size);
    box.setFillColor(color);
    box.setOutlineThickness(3.f);
    box.setOutlineColor(sf::Color(40, 40, 40));
}

Appliance::~Appliance() {}
bool Appliance::autoStart() const { return true; }
bool Appliance::pressButton(sf::Vector2f, std::string&) { return false; }
bool Appliance::contains(sf::Vector2f p) const { return box.getGlobalBounds().contains(p); }
sf::FloatRect Appliance::bounds() const { return box.getGlobalBounds(); }
const std::string& Appliance::getLabel() const { return label; }

int Appliance::capacity() const
{
    // Keep an occupied second bay accessible even when the player switches
    // back to the classic skin. After it is emptied, capacity returns to one.
    return (unlockedCapacity == 2 || bays[1].item) ? 2 : 1;
}

int Appliance::bayAt(sf::Vector2f p) const
{
    if (capacity() == 1) return 0;
    return p.x < box.getPosition().x + box.getSize().x / 2.f ? 0 : 1;
}

void Appliance::selectBay(int bay)
{
    if (bay >= 0 && bay < capacity()) selectedBay = bay;
}

Food* Appliance::foodAt(int bay)
{
    if (bay < 0 || bay > 1) return nullptr;
    return bays[bay].item.get();
}
const Food* Appliance::foodAt(int bay) const
{
    if (bay < 0 || bay > 1) return nullptr;
    return bays[bay].item.get();
}

bool Appliance::isEmpty() const { return !bays[0].item && !bays[1].item; }
bool Appliance::isRunning() const
{
    for (int i = 0; i < capacity(); ++i)
        if (bays[i].item && bays[i].running && !bays[i].finished) return true;
    return false;
}
bool Appliance::canTakeAt(int bay) const
{
    if (bay < 0 || bay >= capacity()) return false;
    const Bay& b = bays[bay];
    return b.item && (b.finished || !b.running);
}
bool Appliance::canTake() const
{
    for (int i = 0; i < capacity(); ++i)
        if (canTakeAt(i)) return true;
    return false;
}

// Places food into one free machine bay.
bool Appliance::putAt(std::unique_ptr<Food>& food, int bay)
{
    if (bay < 0 || bay >= capacity() || bays[bay].item || !food || !accepts(*food)) return false;
    Bay& b = bays[bay];
    b.item = std::move(food);
    b.timer = 0.f;
    b.overtime = 0.f;
    b.finished = false;
    b.burnt = false;
    b.running = autoStart();
    selectedBay = bay;
    return true;
}
bool Appliance::put(std::unique_ptr<Food>& food)
{
    for (int i = 0; i < capacity(); ++i)
        if (putAt(food, i)) return true;
    return false;
}

bool Appliance::useToolAt(std::unique_ptr<Food>& hand, int bay)
{
    Food* food = foodAt(bay);
    if (!food || !hand || !hand->isStraw() || !food->canTakeStraw()) return false;
    food->addStraw();
    hand.reset();
    selectedBay = bay;
    return true;
}
bool Appliance::useTool(std::unique_ptr<Food>& hand)
{
    if (useToolAt(hand, selectedBay)) return true;
    for (int i = 0; i < capacity(); ++i)
        if (i != selectedBay && useToolAt(hand, i)) return true;
    return false;
}

bool Appliance::needsButton(int bay) const
{
    return foodAt(bay) && !bays[bay].running && !bays[bay].finished;
}
int Appliance::waitingBay() const
{
    // Buttons work on the selected bay, or the next waiting bay.
    if (selectedBay < capacity() && needsButton(selectedBay)) return selectedBay;
    for (int i = 0; i < capacity(); ++i)
        if (needsButton(i)) return i;
    return -1;
}

void Appliance::start(int bay)
{
    if (bay < 0) bay = waitingBay();
    if (bay < 0 || bay >= capacity()) return;
    Bay& b = bays[bay];
    if (b.item && !b.finished)
    {
        b.running = true;
        b.timer = 0.f;
        selectedBay = bay;
    }
}
// Returns finished food from the chosen machine bay.
std::unique_ptr<Food> Appliance::takeAt(int bay)
{
    if (!canTakeAt(bay)) return nullptr;
    Bay& b = bays[bay];
    b.running = false;
    b.finished = false;
    b.burnt = false;
    b.timer = 0.f;
    b.overtime = 0.f;
    return std::move(b.item);
}
std::unique_ptr<Food> Appliance::take()
{
    if (canTakeAt(selectedBay)) return takeAt(selectedBay);
    for (int i = 0; i < capacity(); ++i)
        if (canTakeAt(i)) return takeAt(i);
    return nullptr;
}

// A restart clears both chambers, including cooking and burn timers.
std::string Appliance::insertionMessage(int bay) const
{
    return "Cooking in bay " + std::to_string(bay + 1) + "...";
}

// Clears the stored content so a restart is clean.
void Appliance::reset()
{
    for (Bay& bay : bays)
    {
        bay.item.reset();
        bay.timer = 0.f;
        bay.overtime = 0.f;
        bay.running = false;
        bay.finished = false;
        bay.burnt = false;
    }
    clock = 0.f;
    selectedBay = 0;
}

// Advances the state by the time elapsed since the previous frame.
void Appliance::update(float dt)
{
    clock += dt;
    for (Bay& b : bays)
    {
        if (!b.item) continue;
        if (!b.finished)
        {
            if (!b.running) continue;
            b.timer += dt * speed;
            if (b.timer >= duration)
            {
                b.timer = duration;
                b.item->cook();
                b.finished = true;
            }
        }
        else if (burnTime > 0.f && !b.burnt)
        {
            b.overtime += dt;
            if (b.overtime >= burnTime * burnMultiplier)
            {
                b.overtime = burnTime * burnMultiplier;
                b.item->burn();
                b.burnt = true;
            }
        }
    }
}

void Appliance::setSkin(const std::string& image, float speedMultiplier)
{
    setUpgrade(image, speedMultiplier, 1, 1.f);
}
void Appliance::setUpgrade(const std::string& image, float speedMultiplier, int newCapacity, float newBurnMultiplier)
{
    sprite = image;
    speed = std::max(0.1f, speedMultiplier);
    unlockedCapacity = std::clamp(newCapacity, 1, 2);
    burnMultiplier = std::max(1.f, newBurnMultiplier);
    if (capacity() == 1) selectedBay = 0;
}
void Appliance::setGlow(bool on) { glow = on; }
void Appliance::setPointer(sf::Vector2f p) { pointer = p; }

void Appliance::drawNameplate(sf::RenderTarget& target) const
{
    sf::Vector2f pos = box.getPosition();
    sf::Vector2f size = box.getSize();
    std::string text = label + (capacity() == 2 ? " x2" : "");
    float tw = UI::textWidth(text, 12) + 20.f;
    sf::Vector2f p(pos.x + (size.x - tw) / 2.f, pos.y + size.y + extraBelow + 2.f);
    UI::roundRect(target, p, sf::Vector2f(tw, 20.f), 10.f, sf::Color(255, 247, 240), UI::ink, 2.f);
    UI::textCentered(target, text, p + sf::Vector2f(tw / 2.f, 10.f), 12, UI::ink);
}

// Draws the current appearance of this object.
void Appliance::draw(sf::RenderTarget& target, const sf::Font*) const
{
    sf::Vector2f pos = box.getPosition();
    sf::Vector2f size = box.getSize();
    if (glow)
    {
        float pulse = 0.5f + 0.5f * std::sin(clock * 6.f);
        UI::roundRect(target, pos - sf::Vector2f(4.f, 4.f), size + sf::Vector2f(8.f, 8.f), 16.f,
                      sf::Color(255, 255, 255, static_cast<std::uint8_t>(50 + 60 * pulse)), sf::Color(255, 255, 255, 220), 2.f);
    }
    if (!Assets::drawFit(target, "sprites/" + sprite + ".png", pos, size, true)) target.draw(box);

    // The upgraded sprite has two separately clickable chambers and two progress bars.
    // A customer can receive either item as soon as its OWN timer completes.
    if (capacity() == 2)
    {
        for (int i = 0; i < 2; ++i)
        {
            sf::Vector2f bp(pos.x + size.x * (i == 0 ? 0.09f : 0.52f), pos.y + size.y * 0.29f);
            sf::Vector2f bs(size.x * 0.39f, size.y * 0.42f);
            UI::roundRect(target, bp, bs, 8.f, sf::Color(255, 247, 229, 180), sf::Color(155, 108, 101, 205), 1.7f);
            UI::text(target, std::to_string(i + 1), bp + sf::Vector2f(4.f, 0.f), 12, UI::ink);
            const Bay& b = bays[i];
            if (b.item)
            {
                b.item->draw(target, bp + sf::Vector2f(bs.x / 2.f, bs.y * 0.76f), std::min(0.55f, itemScale * 0.66f));
                float fraction = b.finished ? 1.f : (b.running ? b.timer / duration : 0.f);
                float allowed = burnTime * burnMultiplier;
                sf::Color barColor = b.burnt ? sf::Color(55, 51, 55) : b.finished ? sf::Color(116, 192, 99) : sf::Color(255, 212, 90);
                if (b.finished && allowed > 0.f && b.overtime / allowed > 0.75f) barColor = sf::Color(240, 110, 110);
                UI::bar(target, bp + sf::Vector2f(3.f, bs.y - 3.f), sf::Vector2f(bs.x - 6.f, 5.f), fraction, barColor, sf::Color(229, 197, 186));
            }
        }
        UI::roundRect(target, sf::Vector2f(pos.x + size.x * 0.487f, pos.y + size.y * 0.29f),
                      sf::Vector2f(3.f, size.y * 0.42f), 1.f, sf::Color(109, 71, 72, 190));
    }
    else if (bays[0].item)
    {
        const Bay& b = bays[0];
        b.item->draw(target, pos + itemOffset, itemScale);
        float barW = size.x - 36.f;
        sf::Vector2f barPos(pos.x + 18.f, pos.y + size.y - 14.f);
        float fraction = b.finished ? 1.f : (b.running ? b.timer / duration : 0.f);
        sf::Color barColor(250, 220, 60);
        if (b.finished)
        {
            float grace = burnTime * burnMultiplier;
            float f = grace > 0.f ? b.overtime / grace : 0.f;
            barColor = sf::Color(static_cast<std::uint8_t>(80 + 150 * f), static_cast<std::uint8_t>(230 - 180 * f), static_cast<std::uint8_t>(80 - 40 * f));
            if (b.burnt) barColor = sf::Color(30, 30, 30);
        }
        UI::bar(target, barPos, sf::Vector2f(barW, 9.f), fraction, barColor, sf::Color(40, 25, 30, 220));
    }
    if (capacity() == 1 && bays[0].item)
    {
        if (bays[0].burnt)
            UI::pill(target, "BURNT - bin it!", sf::Vector2f(pos.x + size.x / 2.f, pos.y + size.y - 34.f),
                     12, sf::Color(70, 50, 55), sf::Color::White);
        else if (bays[0].finished && burnTime > 0.f)
            UI::pill(target, "READY - take it!", sf::Vector2f(pos.x + size.x / 2.f, pos.y + size.y - 34.f),
                     12, sf::Color(130, 215, 100), UI::ink);
    }
    // With two bays, show separate compact statuses (never overlapping pills).
    if (capacity() == 2)
        for (int i = 0; i < 2; ++i)
        {
            const Bay& b = bays[i];
            if (!b.item || (!b.finished && !b.burnt)) continue;
            sf::Vector2f center(pos.x + size.x * (i == 0 ? 0.28f : 0.72f), pos.y + size.y * 0.34f);
            UI::textCentered(target, b.burnt ? "BURNT" : "READY", center, 10,
                             b.burnt ? sf::Color(205, 55, 55) : sf::Color(38, 142, 72));
        }
    drawNameplate(target);
}
