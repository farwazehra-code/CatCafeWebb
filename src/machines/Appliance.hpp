#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <memory>
#include <string>
#include "Food.hpp"

// Base class for all appliances. The four child classes override accepts()
// and rejectMessage(), while drink machines also override pressButton().
// This is INHERITANCE + RUNTIME POLYMORPHISM used by the actual game.
class Appliance
{
protected:
    // Each bay has its OWN food and cooking/burning timer.
    class Bay
{
public:
        std::unique_ptr<Food> item;
        float timer = 0.f;
        float overtime = 0.f;
        bool running = false;
        bool finished = false;
        bool burnt = false;
    };

    sf::RectangleShape box;
    std::string label;
    std::string sprite;
    std::array<Bay, 2> bays;
    sf::Vector2f itemOffset;
    float itemScale;
    float duration;
    float burnTime;
    float speed;
    float burnMultiplier;
    float extraBelow;
    float clock;
    bool glow;
    sf::Vector2f pointer;
    int unlockedCapacity;
    int selectedBay;

    virtual bool autoStart() const;
    void drawNameplate(sf::RenderTarget& target) const;
    Food* foodAt(int bay);
    const Food* foodAt(int bay) const;
    bool needsButton(int bay) const;
    int waitingBay() const;

public:
    Appliance(const std::string& label, const std::string& sprite, sf::Vector2f pos, sf::Vector2f size,
              sf::Color color, float duration, float burnTime);
    virtual ~Appliance();

    virtual bool accepts(const Food& food) const = 0;
    virtual std::string rejectMessage() const = 0;
    virtual std::string insertionMessage(int bay) const;
    virtual bool pressButton(sf::Vector2f p, std::string& message);

    bool contains(sf::Vector2f p) const;
    sf::FloatRect bounds() const;
    const std::string& getLabel() const;
    int capacity() const;
    int bayAt(sf::Vector2f p) const;
    void selectBay(int bay);
    bool isEmpty() const;
    bool isRunning() const;
    bool canTake() const;
    bool canTakeAt(int bay) const;
    bool put(std::unique_ptr<Food>& food);
    bool putAt(std::unique_ptr<Food>& food, int bay);
    bool useTool(std::unique_ptr<Food>& hand);
    bool useToolAt(std::unique_ptr<Food>& hand, int bay);
    void start(int bay = -1);
    std::unique_ptr<Food> take();
    std::unique_ptr<Food> takeAt(int bay);
    void update(float dt);
    void reset();
    void setSkin(const std::string& spriteName, float speedMultiplier);
    void setUpgrade(const std::string& spriteName, float speedMultiplier, int newCapacity, float newBurnMultiplier);
    void setGlow(bool on);
    void setPointer(sf::Vector2f p);
    virtual void draw(sf::RenderTarget& target, const sf::Font* font) const;
};
