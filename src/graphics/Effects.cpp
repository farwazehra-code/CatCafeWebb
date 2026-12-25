// Floating scores, hearts and small animation effects.
#include "Effects.hpp"
#include "Assets.hpp"
#include "UI.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstdint>

void Effects::text(sf::Vector2f pos, const std::string& str, sf::Color color, unsigned size, const std::string& icon)
{
    floaters.push_back({str, icon, pos, sf::Vector2f(0.f, -38.f), color, size, 1.6f, 1.6f});
}

void Effects::coins(sf::Vector2f pos, int amount)
{
    floaters.push_back({"+" + std::to_string(amount), "ui/coin.png", pos, sf::Vector2f(0.f, -48.f), sf::Color(255, 236, 120), 26, 1.8f, 1.8f});
}

void Effects::heart(sf::Vector2f pos)
{
    hearts.push_back({pos, static_cast<float>(std::rand() % 21 - 10), 1.3f});
}

void Effects::fly(const std::string& sprite, sf::Vector2f from, sf::Vector2f to, float width)
{
    flyers.push_back({sprite, from, to, 0.38f, 0.38f, width});
}

void Effects::angrySmoke(sf::Vector2f pos)
{
    for (int i = 0; i < 3; ++i)
    {
        float ox = static_cast<float>(std::rand() % 33 - 16);
        float oy = static_cast<float>(std::rand() % 13 - 6);
        float vx = static_cast<float>(std::rand() % 29 - 14);
        float vy = -38.f - static_cast<float>(std::rand() % 24);
        sf::Color col = (i % 2 == 0) ? sf::Color(215, 70, 70, 210) : sf::Color(115, 45, 50, 200);
        puffs.push_back({pos + sf::Vector2f(ox, oy), sf::Vector2f(vx, vy), 8.f + static_cast<float>(i * 2), 14.f, col, 0.85f, 0.85f});
    }
}

void Effects::eatSmoke(sf::Vector2f pos)
{
    for (int i = 0; i < 3; ++i)
    {
        float ox = static_cast<float>(std::rand() % 35 - 17);
        float oy = static_cast<float>(std::rand() % 15 - 7);
        float vx = static_cast<float>(std::rand() % 25 - 12);
        float vy = -24.f - static_cast<float>(std::rand() % 18);
        sf::Color col = (i % 2 == 0) ? sf::Color(255, 246, 236, 215) : sf::Color(255, 214, 224, 200);
        puffs.push_back({pos + sf::Vector2f(ox, oy), sf::Vector2f(vx, vy), 9.f + static_cast<float>(i * 2), 16.f, col, 0.7f, 0.7f});
    }
}

// Advances the state by the time elapsed since the previous frame.
void Effects::update(float dt)
{
    for (Floater& f : floaters)
    {
        f.life -= dt;
        f.pos += f.vel * dt;
        f.vel.y *= 0.985f;
    }
    for (Flyer& f : flyers) f.life -= dt;
    for (Heart& h : hearts)
    {
        h.life -= dt;
        h.pos.y -= 34.f * dt;
        h.pos.x += h.drift * dt;
    }
    for (SmokePuff& p : puffs)
    {
        p.life -= dt;
        p.pos += p.vel * dt;
        p.radius += p.grow * dt;
    }
    for (std::size_t i = 0; i < floaters.size(); )
    {
        if (floaters[i].life <= 0.f) floaters.erase(floaters.begin() + i);
        else i++;
    }
    for (std::size_t i = 0; i < flyers.size(); )
    {
        if (flyers[i].life <= 0.f) flyers.erase(flyers.begin() + i);
        else i++;
    }
    for (std::size_t i = 0; i < hearts.size(); )
    {
        if (hearts[i].life <= 0.f) hearts.erase(hearts.begin() + i);
        else i++;
    }
    for (std::size_t i = 0; i < puffs.size(); )
    {
        if (puffs[i].life <= 0.f) puffs.erase(puffs.begin() + i);
        else i++;
    }

}

// Draws the current appearance of this object.
void Effects::draw(sf::RenderTarget& target) const
{
    for (const Flyer& f : flyers)
    {
        float t = 1.f - f.life / f.maxLife;
        float e = 1.f - (1.f - t) * (1.f - t);
        sf::Vector2f p = f.from + (f.to - f.from) * e;
        p.y -= std::sin(t * 3.14159f) * 40.f;
        Assets::drawCentered(target, f.sprite, p, f.width * (1.f - 0.35f * t));
    }
    for (const SmokePuff& p : puffs)
    {
        float a = std::clamp(p.life / p.maxLife, 0.f, 1.f);
        sf::Color c = p.color;
        c.a = static_cast<std::uint8_t>(static_cast<float>(p.color.a) * a);
        sf::CircleShape circle(p.radius, 18);
        circle.setOrigin(sf::Vector2f(p.radius, p.radius));
        circle.setPosition(p.pos);
        circle.setFillColor(c);
        target.draw(circle);
    }
    for (const Heart& h : hearts)
    {
        float a = std::min(1.f, h.life / 0.5f);
        Assets::drawAnchor(target, "ui/heart.png", h.pos, 22.f, 0.5f, 0.5f, false, sf::Color(255, 255, 255, static_cast<std::uint8_t>(255 * a)));
    }
    for (const Floater& f : floaters)
    {
        float a = std::min(1.f, f.life / (f.maxLife * 0.4f));
        std::uint8_t alpha = static_cast<std::uint8_t>(255 * a);
        sf::Color c = f.color;
        c.a = alpha;
        sf::Color o = UI::ink;
        o.a = alpha;
        float tw = UI::textWidth(f.text, f.size);
        float iw = f.icon.empty() ? 0.f : static_cast<float>(f.size) + 4.f;
        float x = f.pos.x - (tw + iw) / 2.f;
        if (!f.icon.empty())
            Assets::drawAnchor(target, f.icon, sf::Vector2f(x, f.pos.y + static_cast<float>(f.size) * 0.55f), static_cast<float>(f.size), 0.f, 0.5f,
                               false, sf::Color(255, 255, 255, alpha));
        UI::text(target, f.text, sf::Vector2f(x + iw, f.pos.y), f.size, c, UI::Align::Left, true, o, 2.5f);
    }
}

void Effects::clear()
{
    floaters.clear();
    flyers.clear();
    hearts.clear();
    puffs.clear();
}
