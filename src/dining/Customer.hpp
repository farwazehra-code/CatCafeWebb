#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Orders.hpp"

enum class CState
{
    InQueue,     // walking to / waiting at the counter, order not taken yet
    ToSeat,      // order taken, walking to a table
    Waiting,     // sitting at a table, waiting for the food (patience counting down)
    Eating,      // got everything, paying
    Leaving      // walking out the door
};

class Customer
{
public:
    int id = 0;
    int look = 0;                   // which of the 8 character designs
    sf::Vector2f pos;               // feet position
    sf::Vector2f target;
    CState state = CState::InQueue;
    Order order;
    float patience = 30.f;          // seconds left
    float maxPatience = 30.f;
    int seat = -1;
    int cat = -1;                   // index into the cats vector, -1 = no cat
    float catBonus = 0.f;           // seconds added by the cat
    float timer = 0.f;              // eating timer
    float clock = 0.f;              // animation phase
    float sitBlend = 0.f;           // 0..1 smooth sitting settle transition
    float petTimer = 0.f;           // petting/playing animation timer when with a cat
    float eatSmokeTimer = 0.f;      // smoky eating animation timer
    float angrySmokeTimer = 0.f;    // angry steam puff timer
    bool hasSeatedCat = false;      // true once assigned cat arrives at the table
    bool happy = false;
    bool angry = false;
    bool moving = false;
    std::vector<ItemKind> onTable;  // dishes already served

    float fraction() const;
    std::string mood() const;
    std::string sprite() const;     // chars/cust_<look>_<mood>.png
    sf::FloatRect hitbox() const;
    bool isSeated() const;
    void walkTowardTarget(float dt);
};
