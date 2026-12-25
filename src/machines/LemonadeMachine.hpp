#pragma once
#include "Appliance.hpp"

// Put an empty glass under the spout, press POUR, then add a straw.
class LemonadeMachine : public Appliance
{
private:
    sf::FloatRect pourButton;   // painted button
    sf::FloatRect pourChip;     // big labelled chip under the machine

protected:
    bool autoStart() const override;

public:
    LemonadeMachine(sf::Vector2f pos, sf::Vector2f size);
    bool accepts(const Food& food) const override;
    std::string rejectMessage() const override;
    std::string insertionMessage(int bay) const override;
    bool pressButton(sf::Vector2f p, std::string& message) override;
    void draw(sf::RenderTarget& target, const sf::Font* font) const override;
};
