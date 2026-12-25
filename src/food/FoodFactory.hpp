#pragma once
#include <memory>
#include <string>
class Food;

// One place to create food objects. Adding food does not change the pantry.
class FoodFactory
{
public:
    static std::unique_ptr<Food> create(const std::string& foodName);
};
