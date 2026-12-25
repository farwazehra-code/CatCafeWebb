#pragma once
#include <string>
#include <vector>

// Everything a customer can order.
enum class ItemKind { None, Burger, Cappuccino, Latte, CookieHot, CookieCold, Lemonade };

class ItemInfo
{
public:
    ItemKind kind;
    std::string name;    // shown to the player
    std::string icon;    // ui icon (relative to assets/)
    int price;           // coins
    std::string recipe;  // one-line "how to make it"
};





class OrderLine
{
public:
    ItemKind kind;
    bool delivered;
};

class Order
{
public:
    std::vector<OrderLine> lines;

    // Operator overloading: order += ItemKind::Burger adds an order line.
    Order& operator+=(ItemKind kind);
    // Operator overloading: order == kind checks if that dish is still needed.
    bool operator==(ItemKind kind) const;

    int total() const;                 // coins for the whole order
    int remaining() const;             // lines still to deliver
    bool complete() const;
    int findUndelivered(ItemKind kind) const;   // index or -1
    std::string summary() const;       // "Burger, Latte, Lemonade"
};

// Random combination of 1-4 different categories (burger / coffee / cookie / lemonade).
// Higher levels make bigger orders more likely.


// A small catalogue class owns menu lookup and random order creation.
class OrderBook
{
private:
    static const std::vector<ItemInfo>& table();

public:
    static const ItemInfo& itemInfo(ItemKind kind);
    static std::string shortName(ItemKind kind);
    static const std::vector<ItemKind>& menuItems();
    static Order randomOrder(int level);
};
