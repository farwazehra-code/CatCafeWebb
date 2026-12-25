#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Settings.hpp"

// The five cat breeds. A customer who sits with a cat gets patience * multiplier.
class CatBreed
{
public:
    std::string id;       // sprite name: cats/cat_<id>_sit.png
    std::string name;
    std::string trait;    // short personality line
    float multiplier;     // patience multiplier
};

// The known cat breeds are shared read-only catalogue data.
class CatCatalog
{
public:
    static const std::vector<CatBreed>& breeds();
};

enum class CatState { Resting, Wandering, ToSeat, Seated };

class Cat
{
public:
    int breed = 0;
    sf::Vector2f pos;
    sf::Vector2f target;
    CatState state = CatState::Resting;
    float wait = 2.f;          // time left before wandering off again
    float clock = 0.f;         // animation
    bool faceLeft = false;
    bool arrived = false;      // set for one frame when a ToSeat cat reaches the table
    int customer = -1;         // id of the customer it sits with
    int seat = -1;
    int timesChosen = 0;

    bool isFree() const;
    bool isMoving() const;
    void setTarget(sf::Vector2f t);
    void update(float dt);
    void release();            // customer left: go back to being a cafe cat
    static sf::Vector2f randomRestSpot();
};
