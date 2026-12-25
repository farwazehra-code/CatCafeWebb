// Visuals for the dining room, customers and cats.
#include "Cafe.hpp"
#include "Assets.hpp"
#include "UI.hpp"
#include "Layout.hpp"
#include "Settings.hpp"
#include "SoundManager.hpp"
#include <algorithm>
#include <cmath>

// Drawing code for the dining room; customer state updates stay in Cafe.cpp.
static const float customerWidth = 96.f;
void Cafe::drawBack(sf::RenderTarget& target) const
{
    // The furniture, plants and cat tree are already in the single
    // unified environment image, so no duplicate static sprites are drawn.
    (void)target;
}

void Cafe::drawCat(sf::RenderTarget& target, const Cat& cat) const
{
    const CatBreed& breed = CatCatalog::breeds()[static_cast<std::size_t>(cat.breed)];
    bool lying = cat.state == CatState::Resting && cat.customer < 0;
    sf::CircleShape shadow(20.f, 20);
    shadow.setOrigin(sf::Vector2f(20.f, 20.f));
    shadow.setScale(sf::Vector2f(lying ? 1.5f : 1.1f, 0.3f));
    shadow.setPosition(cat.pos + sf::Vector2f(0.f, -1.f));
    shadow.setFillColor(sf::Color(90, 40, 50, 55));
    if (cat.state != CatState::Seated) target.draw(shadow);

    if (lying)
    {
        float breath = 1.f + 0.015f * std::sin(cat.clock * 2.2f);
        Assets::drawAnchor(target, "cats/cat_" + breed.id + "_loaf.png", cat.pos, 68.f, 0.5f, 1.f, false, sf::Color::White, breath);
    }
    else
    {
        float hop = cat.isMoving() ? std::abs(std::sin(cat.clock * 13.f)) * 5.f : (cat.state == CatState::Seated ? std::abs(std::sin(cat.clock * 5.5f)) * 2.5f : 0.f);
        float sway = cat.state == CatState::Seated ? 1.f + 0.035f * std::sin(cat.clock * 5.5f) : 1.f;
        Assets::drawAnchor(target, "cats/cat_" + breed.id + "_sit.png", cat.pos - sf::Vector2f(0.f, hop), 56.f, 0.5f, 1.f, cat.faceLeft, sf::Color::White, sway);
    }
}

void Cafe::drawCustomer(sf::RenderTarget& target, const Customer& c) const
{
    bool hover = c.hitbox().contains(pointer) && c.state != CState::Leaving;
    if (hover && (c.state == CState::InQueue || c.state == CState::Waiting))
    {
        UI::roundRect(target, c.pos + sf::Vector2f(-42.f, -152.f), sf::Vector2f(84.f, 156.f), 22.f, sf::Color(255, 255, 255, 70), sf::Color(255, 255, 255, 190), 2.f);
    }
    float bounce = c.moving ? std::abs(std::sin(c.clock * 14.f)) * 5.f : 0.f;
    float squash = c.moving ? 1.f + 0.03f * std::sin(c.clock * 28.f) : 1.f + 0.012f * std::sin(c.clock * 2.4f + static_cast<float>(c.id));
    sf::CircleShape shadow(24.f, 20);
    shadow.setOrigin(sf::Vector2f(24.f, 24.f));
    shadow.setScale(sf::Vector2f(1.2f, 0.28f));
    shadow.setPosition(c.pos);
    shadow.setFillColor(sf::Color(90, 40, 50, 50));
    if (!c.isSeated()) target.draw(shadow);
    // Smooth ease-out settle when sitting down, and angry red tint/shake when storming out.
    float sitDip = 0.f;
    if (c.isSeated())
    {
        float ease = 1.f - (1.f - c.sitBlend) * (1.f - c.sitBlend);
        sitDip = (1.f - ease) * 10.f;
        squash *= (1.f - 0.06f * std::sin(ease * 3.14159f));
    }
    float shakeX = (c.state == CState::Leaving && c.angry) ? std::sin(c.clock * 45.f) * 2.f : 0.f;
    sf::Color tint = (c.state == CState::Leaving && c.angry) ? sf::Color(255, 205, 205) : sf::Color::White;
    bool flipSeated = (c.isSeated() && c.seat >= 0 && (c.seat % 2 == 1));
    const float spriteWidth = c.isSeated() ? 88.f : customerWidth;
    Assets::drawAnchor(target, c.sprite(), c.pos + sf::Vector2f(shakeX, -bounce - sitDip), spriteWidth, 0.5f, 1.f, flipSeated, tint, squash);
}

void Cafe::drawCatOverlay(sf::RenderTarget& target, const Cat& cat) const
{
    if (cat.state != CatState::Seated || cat.customer < 0)
    {
        return;
    }
    const Customer* c = find(cat.customer);
    if (!c || !c->isSeated())
    {
        return;
    }

    const CatBreed& breed = CatCatalog::breeds()[static_cast<std::size_t>(cat.breed)];
    std::string mult = std::to_string(breed.multiplier);
    while (mult.size() > 3 && mult.back() == '0')
    {
        mult.pop_back();
    }
    std::string label = breed.name + "  x" + mult;

    float textW = UI::textWidth(label, 11);
    float w = textW + 16.f;
    float h = 20.f;
    float bob = std::sin(cat.clock * 2.5f) * 1.5f;
    sf::Vector2f pos(cat.pos.x - w / 2.f, cat.pos.y - 62.f + bob);

    UI::roundRect(target, pos, sf::Vector2f(w, h), h / 2.f, sf::Color(255, 246, 224), UI::ink, 2.f);
    UI::textCentered(target, label, pos + sf::Vector2f(w / 2.f, h / 2.f), 11, UI::ink);
}

void Cafe::drawOverlay(sf::RenderTarget& target, const Customer& c) const
{
    if (c.state == CState::Eating || c.state == CState::Leaving) return;

    // timer pill
    sf::Vector2f head = headPos(c);
    float w = 86.f, h = 20.f;
    sf::Vector2f pp(head.x - w / 2.f, head.y - h / 2.f + 6.f);
    float frac = std::clamp(c.fraction(), 0.f, 1.f);
    bool urgent = frac < 0.2f && std::fmod(c.clock, 0.6f) < 0.3f;
    UI::roundRect(target, pp, sf::Vector2f(w, h), h / 2.f, urgent ? sf::Color(255, 205, 205) : sf::Color(255, 250, 246), UI::ink, 2.f);
    Assets::drawFit(target, "ui/stopwatch.png", pp + sf::Vector2f(3.f, 2.f), sf::Vector2f(16.f, 16.f), false);
    UI::bar(target, pp + sf::Vector2f(22.f, 7.f), sf::Vector2f(36.f, 7.f), frac, UI::patienceColor(frac), sf::Color(200, 170, 175, 200));
    UI::text(target, std::to_string(std::max(0, static_cast<int>(std::ceil(c.patience)))) + "s", pp + sf::Vector2f(w - 7.f, 2.f), 11, UI::ink, UI::Align::Right, true);

    // order bubble
    std::size_t n = c.order.lines.size();
    float bw = static_cast<float>(n) * 40.f + 8.f, bh = 58.f;
    float bob = c.state == CState::InQueue ? std::sin(c.clock * 3.f) * 2.f : 0.f;
    sf::Vector2f bp(c.pos.x - bw / 2.f, pp.y - bh - 8.f + bob);
    UI::triangle(target, sf::Vector2f(c.pos.x - 6.f, bp.y + bh - 1.f), sf::Vector2f(c.pos.x + 6.f, bp.y + bh - 1.f), sf::Vector2f(c.pos.x, bp.y + bh + 8.f), UI::ink);
    UI::triangle(target, sf::Vector2f(c.pos.x - 4.f, bp.y + bh - 2.f), sf::Vector2f(c.pos.x + 4.f, bp.y + bh - 2.f), sf::Vector2f(c.pos.x, bp.y + bh + 5.f), sf::Color::White);
    UI::roundRect(target, bp, sf::Vector2f(bw, bh), 14.f, sf::Color::White, UI::ink, 2.f);
    for (std::size_t i = 0; i < n; ++i)
    {
        const OrderLine& line = c.order.lines[i];
        sf::Vector2f ip(bp.x + 4.f + 40.f * static_cast<float>(i), bp.y + 5.f);
        Assets::drawAnchor(target, OrderBook::itemInfo(line.kind).icon, ip + sf::Vector2f(20.f, 14.f), 28.f, 0.5f, 0.5f, false,
                           line.delivered ? sf::Color(255, 255, 255, 90) : sf::Color::White);
        // the name under the icon, so Cappuccino and Latte are easy to tell apart
        UI::textCentered(target, OrderBook::shortName(line.kind), ip + sf::Vector2f(20.f, 43.f), 11, line.delivered ? sf::Color(170, 150, 150) : UI::ink);
        if (line.delivered) Assets::drawAnchor(target, "ui/check.png", ip + sf::Vector2f(20.f, 14.f), 20.f, 0.5f, 0.5f);
    }
    if (c.catBonus > 0.f && c.cat >= 0)
    {
        std::string mult = "x" + std::to_string(CatCatalog::breeds()[static_cast<std::size_t>(cats[static_cast<std::size_t>(c.cat)].breed)].multiplier).substr(0, 4);
        sf::Vector2f tp(pp.x + w + 4.f, pp.y);
        UI::roundRect(target, tp, sf::Vector2f(46.f, h), h / 2.f, sf::Color(255, 214, 90), UI::ink, 2.f);
        UI::textCentered(target, mult, tp + sf::Vector2f(23.f, h / 2.f), 11, UI::ink);
    }
}

// Draws the current appearance of this object.
void Cafe::draw(sf::RenderTarget& target) const
{
    // Classic chairs/tables are baked into the unified watercolor background.
    // Alternative purchased seating is drawn here, preserving real customization.
    if (seatStyle != "wood")
        for (int s = 0; s < Layout::seatCount; ++s)
            Assets::drawAnchor(target, "env/seat_" + seatStyle + "_chair.png", sf::Vector2f(Layout::seatX(s), Layout::seatFeetY + 2.f), 74.f);

    // 1. Seated customers, then tables on top of their lap
    for (const Customer& c : customers)
    {
        if (c.isSeated())
        {
            drawCustomer(target, c);
        }
    }
    if (seatStyle != "wood")
    {
        for (int t = 0; t < Layout::tableCount; ++t)
        {
            Assets::drawAnchor(target, "env/seat_" + seatStyle + "_table.png", sf::Vector2f(Layout::tableX(t), Layout::tableTopY), 190.f, 0.5f, 0.f);
        }
    }

    // 2. Seated cats on tables, served dishes, and seated cat labels
    for (const Cat& cat : cats)
    {
        if (cat.state == CatState::Seated)
        {
            drawCat(target, cat);
        }
    }
    for (const Customer& c : customers)
    {
        if (!c.isSeated())
        {
            continue;
        }
        float dir = (c.seat % 2 == 0) ? 1.f : -1.f;
        for (std::size_t i = 0; i < c.onTable.size(); ++i)
        {
            sf::Vector2f p(Layout::seatX(c.seat) - dir * (30.f - 22.f * static_cast<float>(i)), Layout::tableTopY + 26.f);
            Assets::drawAnchor(target, OrderBook::itemInfo(c.onTable[i]).icon, p, 26.f, 0.5f, 0.5f);
        }
    }
    for (const Cat& cat : cats)
    {
        if (cat.state == CatState::Seated)
        {
            drawCatOverlay(target, cat);
        }
    }

    // 3. Roaming cats drawn IN FRONT of tables and BEHIND walking/standing customers
    std::vector<const Cat*> roamingCats;
    for (const Cat& cat : cats)
    {
        if (cat.state != CatState::Seated)
        {
            roamingCats.push_back(&cat);
        }
    }
    for (std::size_t i = 0; i < roamingCats.size(); i++)
        for (std::size_t j = i + 1; j < roamingCats.size(); j++)
            if (roamingCats[j]->pos.y < roamingCats[i]->pos.y)
                std::swap(roamingCats[i], roamingCats[j]);
    for (const Cat* cat : roamingCats)
    {
        drawCat(target, *cat);
    }

    // 4. Walking / standing customers drawn IN FRONT of roaming cats and table labels
    std::vector<const Customer*> walkingCustomers;
    for (const Customer& c : customers)
    {
        if (!c.isSeated())
        {
            walkingCustomers.push_back(&c);
        }
    }
    for (std::size_t i = 0; i < walkingCustomers.size(); i++)
        for (std::size_t j = i + 1; j < walkingCustomers.size(); j++)
            if (walkingCustomers[j]->pos.y < walkingCustomers[i]->pos.y)
                std::swap(walkingCustomers[i], walkingCustomers[j]);
    for (const Customer* c : walkingCustomers)
    {
        drawCustomer(target, *c);
    }

    for (const Customer& c : customers)
    {
        drawOverlay(target, c);
    }
}
