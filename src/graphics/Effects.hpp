#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

// Short-lived visual feedback: floating "+50" text, coins, hearts, flying dishes, smoke puffs.
class Effects
{
private:
    class Floater
{
public:
        std::string text;
        std::string icon;
        sf::Vector2f pos;
        sf::Vector2f vel;
        sf::Color color;
        unsigned size;
        float life, maxLife;
    };
    class Flyer
{
public:
        std::string sprite;
        sf::Vector2f from, to;
        float life, maxLife;
        float width;
    };
    class Heart
{
public:
        sf::Vector2f pos;
        float drift, life;
    };
    class SmokePuff
{
public:
        sf::Vector2f pos;
        sf::Vector2f vel;
        float radius;
        float grow;
        sf::Color color;
        float life, maxLife;
    };
    std::vector<Floater> floaters;
    std::vector<Flyer> flyers;
    std::vector<Heart> hearts;
    std::vector<SmokePuff> puffs;

public:
    void text(sf::Vector2f pos, const std::string& str, sf::Color color, unsigned size = 22, const std::string& icon = "");
    void coins(sf::Vector2f pos, int amount);
    void heart(sf::Vector2f pos);
    void fly(const std::string& sprite, sf::Vector2f from, sf::Vector2f to, float width = 48.f);
    void angrySmoke(sf::Vector2f pos);
    void eatSmoke(sf::Vector2f pos);
    void clear();   // remove everything (used when a new day starts)
    void update(float dt);
    void draw(sf::RenderTarget& target) const;
};
