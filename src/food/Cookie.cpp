// Cold, heated and burnt cookie states.
#include "Cookie.hpp"

Cookie::Cookie()
    : Food("Cookie", sf::Color(255, 182, 193), sf::Vector2f(66.f, 66.f), 70.f), heated(false), burnt(false)
{
}

bool Cookie::canGoInMicrowave() const
{
    return !heated && !burnt;
}

bool Cookie::isReady() const
{
    return !burnt;
}

bool Cookie::isBurnt() const
{
    return burnt;
}

void Cookie::cook()
{
    heated = true;
}

void Cookie::burn()
{
    burnt = true;
    color = sf::Color(15, 15, 15);
}

ItemKind Cookie::orderKind() const
{
    if (burnt) return ItemKind::None;
    return heated ? ItemKind::CookieHot : ItemKind::CookieCold;
}

std::string Cookie::spriteName() const
{
    if (burnt) return "cookie_burnt";
    return heated ? "cookie_hot" : "cookie";
}

std::string Cookie::status() const
{
    if (burnt) return "Burnt Cookie";
    return heated ? "Hot Cookie" : "Cold Cookie";
}
