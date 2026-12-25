// Menu entries and randomly generated customer orders.
#include "Orders.hpp"
#include <algorithm>
#include <cstdlib>

const std::vector<ItemInfo>& OrderBook::table()
    {
        static const std::vector<ItemInfo> items = {
            {ItemKind::None, "Nothing", "ui/check.png", 0, ""},
            {ItemKind::Burger, "Burger", "ui/ico_burger.png", 30,
             "Fry a Patty in the Fryer, then put Bun + Patty + Bun on the Plate and pick the burger up."},
            {ItemKind::Cappuccino, "Cappuccino", "ui/ico_cappuccino.png", 25,
             "Mug -> Coffee Machine -> press the CAPPUCCINO button."},
            {ItemKind::Latte, "Latte", "ui/ico_latte.png", 22,
             "Mug -> Coffee Machine -> press the LATTE button."},
            {ItemKind::CookieHot, "Hot Cookie", "ui/ico_cookie_hot.png", 14,
             "Cookie -> Microwave. Take it out when READY (before it burns!)."},
            {ItemKind::CookieCold, "Cold Cookie", "ui/ico_cookie_cold.png", 12,
             "Take a Cookie from the box and serve it as it is - do not heat it."},
            {ItemKind::Lemonade, "Lemonade", "ui/ico_lemonade.png", 18,
             "Glass -> Lemonade Machine -> POUR, then click the glass with a Straw."},
        };
        return items;
}

const ItemInfo& OrderBook::itemInfo(ItemKind kind)
{
    return table()[static_cast<std::size_t>(kind)];
}

std::string OrderBook::shortName(ItemKind kind)
{
    switch (kind)
    {
    case ItemKind::Burger: return "Burger";
    case ItemKind::Cappuccino: return "Capp.";
    case ItemKind::Latte: return "Latte";
    case ItemKind::CookieHot: return "Hot";
    case ItemKind::CookieCold: return "Cold";
    case ItemKind::Lemonade: return "Lemon";
    default: return "";
    }
}

const std::vector<ItemKind>& OrderBook::menuItems()
{
    static const std::vector<ItemKind> items = {ItemKind::Burger, ItemKind::Cappuccino, ItemKind::Latte,
                                                ItemKind::CookieHot, ItemKind::CookieCold, ItemKind::Lemonade};
    return items;
}

// Adds one requested dish to this order.
Order& Order::operator+=(ItemKind kind)
{
    lines.push_back({kind, false});
    return *this;
}

// Checks whether a dish is still missing from this order.
bool Order::operator==(ItemKind kind) const
{
    return findUndelivered(kind) >= 0;
}

int Order::total() const
{
    int sum = 0;
    for (const OrderLine& line : lines) sum += OrderBook::itemInfo(line.kind).price;
    return sum;
}

int Order::remaining() const
{
    int n = 0;
    for (const OrderLine& line : lines)
        if (!line.delivered) n++;
    return n;
}

bool Order::complete() const
{
    return !lines.empty() && remaining() == 0;
}

int Order::findUndelivered(ItemKind kind) const
{
    for (std::size_t i = 0; i < lines.size(); ++i)
        if (!lines[i].delivered && lines[i].kind == kind) return static_cast<int>(i);
    return -1;
}

std::string Order::summary() const
{
    std::string s;
    for (const OrderLine& line : lines)
    {
        if (!s.empty()) s += ", ";
        s += OrderBook::itemInfo(line.kind).name;
    }
    return s;
}

// Picks a few different menu categories for a customer.
Order OrderBook::randomOrder(int level)
{
    // weights for 1,2,3,4 different categories
    int w1 = 35, w2 = 45, w3 = 20 + 5 * std::min(level - 1, 6), w4 = level >= 3 ? std::min(15, 4 * (level - 2)) : 0;
    if (level > 1) w1 = std::max(10, w1 - 4 * (level - 1));
    int roll = std::rand() % (w1 + w2 + w3 + w4);
    int count = roll < w1 ? 1 : roll < w1 + w2 ? 2 : roll < w1 + w2 + w3 ? 3 : 4;

    int categories[4] = {0, 1, 2, 3};  // burger, coffee, cookie, lemonade
    for (int index = 3; index > 0; index--)
    {
        int other = std::rand() % (index + 1);
        std::swap(categories[index], categories[other]);
    }

    Order order;
    for (int index = 0; index < count; index++)
    {
        int c = categories[index];
        ItemKind kind = ItemKind::Burger;
        if (c == 1) kind = (std::rand() % 2 == 0) ? ItemKind::Cappuccino : ItemKind::Latte;
        else if (c == 2) kind = (std::rand() % 2 == 0) ? ItemKind::CookieHot : ItemKind::CookieCold;
        else if (c == 3) kind = ItemKind::Lemonade;
        order += kind;
    }
    return order;
}
