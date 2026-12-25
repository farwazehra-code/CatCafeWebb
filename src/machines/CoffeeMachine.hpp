#pragma once
#include "Appliance.hpp"

// Two clearly labelled buttons: CAPPUCCINO (dark) and LATTE (light).
// They exist twice: painted on the machine and as big label chips underneath it.
class CoffeeMachine : public Appliance
{
private:
    sf::FloatRect cappuccinoButton;   // painted button on the sprite
    sf::FloatRect latteButton;
    sf::FloatRect cappuccinoChip;     // big labelled chip under the machine
    sf::FloatRect latteChip;
    void drawChip(sf::RenderTarget& target, const sf::FloatRect& rect,
                  const std::string& text, sf::Color fill,
                  sf::Color textColor, bool ready, float pulse) const;

protected:
    bool autoStart() const override;

public:
    CoffeeMachine(sf::Vector2f pos, sf::Vector2f size);
    bool accepts(const Food& food) const override;
    std::string rejectMessage() const override;
    std::string insertionMessage(int bay) const override;
    bool pressButton(sf::Vector2f p, std::string& message) override;
    void draw(sf::RenderTarget& target, const sf::Font* font) const override;
};
