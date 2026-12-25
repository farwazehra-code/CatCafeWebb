#pragma once
#include <string>

// A tiny interface lets the cafe report events without depending on Game.
class MessageListener
{
public:
    virtual ~MessageListener() = default;
    virtual void onMessage(const std::string& text) = 0;
};

// The shop requests actions through this interface instead of knowing Game.
class ShopListener
{
public:
    virtual ~ShopListener() = default;
    virtual void onShopChanged() = 0;
};
