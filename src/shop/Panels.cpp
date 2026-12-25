// The cats, menu/orders, and shop pop-up screens.
#include "Panels.hpp"
#include "Assets.hpp"
#include "UI.hpp"
#include "Settings.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <sstream>

// ------------------------------------------------------------------ Panel

sf::FloatRect Panel::closeRect() const
{
    return sf::FloatRect(rect.position + sf::Vector2f(rect.size.x - 54.f, -14.f), sf::Vector2f(44.f, 44.f));
}

// Keep construction and small methods next to the panel implementations.
PanelContext::PanelContext(Cafe& room, Inventory& inventory, MessageListener& receiver,
                           ShopListener& shopReceiver)
    : cafe(room), inv(inventory), messages(receiver), shop(shopReceiver) {}
Panel::Panel(PanelContext& context) : ctx(context) {}
Panel::~Panel() {}
void Panel::open() { opened = true; }
void Panel::close() { opened = false; }
bool Panel::isOpen() const { return opened; }
bool Panel::isVisible() const { return opened || anim > 0.01f; }
void Panel::wheel(float) {}
CatsPanel::CatsPanel(PanelContext& c) : Panel(c) {}
MenuPanel::MenuPanel(PanelContext& c) : Panel(c) {}
CatalogPanel::CatalogPanel(PanelContext& c) : Panel(c) {}
std::string CatsPanel::title() const { return "Our Cats"; }
std::string MenuPanel::title() const { return "Menu & Orders"; }
std::string CatalogPanel::title() const { return "Shop - All Upgrades"; }
void MenuPanel::openTab(int newTab) { tab = newTab; open(); }
int MenuPanel::currentTab() const { return tab; }

// Advances the state by the time elapsed since the previous frame.
void Panel::update(float dt)
{
    anim = std::clamp(anim + (opened ? 1.f : -1.f) * dt * 7.f, 0.f, 1.f);
}

// Draws the current appearance of this object.
void Panel::draw(sf::RenderTarget& target, sf::Vector2f pointer)
{
    if (!isVisible()) return;
    UI::dim(target, static_cast<int>(150.f * anim));
    UI::panelFrame(target, rect, title(), closeRect().contains(pointer));
    drawContent(target, pointer);
}

bool Panel::click(sf::Vector2f p)
{
    if (!opened) return false;
    if (closeRect().contains(p))
    {
        close();
        return true;
    }
    if (!rect.contains(p) && !sf::FloatRect(rect.position + sf::Vector2f(0.f, -30.f), sf::Vector2f(rect.size.x, 40.f)).contains(p))
    {
        close();   // click outside the window closes it
        return true;
    }
    clickContent(p);
    return true;
}

// ------------------------------------------------------------------ Cats

void CatsPanel::drawContent(sf::RenderTarget& target, sf::Vector2f)
{
    UI::textCentered(target, "Customers who sit with a cat wait longer! Every customer picks a free cat at random.",
                     sf::Vector2f(rect.position.x + rect.size.x / 2.f, rect.position.y + 52.f), 15, UI::brown, false);
    UI::textCentered(target, "Base patience: " + std::to_string(static_cast<int>(Settings::basePatience)) + "s   |   cat multiplier is applied on top",
                     sf::Vector2f(rect.position.x + rect.size.x / 2.f, rect.position.y + 76.f), 13, UI::pinkDark, false);

    const auto& breeds = CatCatalog::breeds();
    const auto& cats = ctx.cafe.allCats();
    float cw = 172.f, gap = 18.f;
    float total = cw * static_cast<float>(breeds.size()) + gap * static_cast<float>(breeds.size() - 1);
    float x0 = rect.position.x + (rect.size.x - total) / 2.f;
    float y0 = rect.position.y + 110.f;
    for (std::size_t i = 0; i < breeds.size(); ++i)
    {
        const CatBreed& b = breeds[i];
        const Cat& cat = cats[i];
        sf::Vector2f p(x0 + (cw + gap) * static_cast<float>(i), y0);
        UI::roundRect(target, p, sf::Vector2f(cw, 380.f), 20.f, sf::Color(255, 255, 255), UI::ink, 3.f);
        UI::roundRect(target, p + sf::Vector2f(8.f, 8.f), sf::Vector2f(cw - 16.f, 118.f), 14.f, UI::pinkLight);
        Assets::drawFit(target, "cats/cat_" + b.id + "_head.png", p + sf::Vector2f(26.f, 12.f), sf::Vector2f(cw - 52.f, 110.f), false);
        UI::textCentered(target, b.name, p + sf::Vector2f(cw / 2.f, 148.f), 22, UI::ink);
        std::vector<std::string> lines = UI::wrap(b.trait, 12, cw - 24.f, false);
        for (std::size_t l = 0; l < lines.size() && l < 2; ++l)
            UI::textCentered(target, lines[l], p + sf::Vector2f(cw / 2.f, 176.f + 16.f * static_cast<float>(l)), 12, UI::brown, false);

        std::string mult = std::to_string(b.multiplier).substr(0, 4);
        UI::pill(target, "x" + mult + " patience", p + sf::Vector2f(cw / 2.f, 230.f), 15, sf::Color(255, 214, 90), UI::ink);
        int bonus = static_cast<int>(Settings::basePatience * (1.f + ctx.cafe.patienceBonus) * (b.multiplier - 1.f) + 0.5f);
        UI::textCentered(target, "+" + std::to_string(bonus) + "s per customer", p + sf::Vector2f(cw / 2.f, 264.f), 14, UI::pinkDark);

        std::string status = "Relaxing";
        sf::Color dot(120, 200, 120);
        if (cat.state == CatState::Seated || cat.state == CatState::ToSeat)
        {
            status = "At table " + std::to_string(cat.seat / 2 + 1);
            dot = sf::Color(240, 120, 160);
        }
        else if (cat.state == CatState::Wandering)
            status = "Strolling";
        UI::circle(target, p + sf::Vector2f(cw / 2.f - UI::textWidth(status, 13, false) / 2.f - 10.f, 300.f), 5.f, dot, UI::ink, 1.5f);
        UI::textCentered(target, status, p + sf::Vector2f(cw / 2.f + 6.f, 300.f), 13, UI::ink, false);
        UI::textCentered(target, "Visits: " + std::to_string(cat.timesChosen), p + sf::Vector2f(cw / 2.f, 332.f), 13, UI::brown, false);
        Assets::drawAnchor(target, "ui/paw.png", p + sf::Vector2f(cw / 2.f, 366.f), 22.f, 0.5f, 0.5f);
    }
}

bool CatsPanel::clickContent(sf::Vector2f)
{
    return false;
}

// ------------------------------------------------------------------ Menu / Orders

sf::FloatRect MenuPanel::tabRect(int i) const
{
    return sf::FloatRect(sf::Vector2f(rect.position.x + rect.size.x / 2.f - 160.f + 164.f * static_cast<float>(i), rect.position.y + 40.f), sf::Vector2f(156.f, 40.f));
}

void MenuPanel::drawContent(sf::RenderTarget& target, sf::Vector2f pointer)
{
    UI::button(target, tabRect(0), "Menu", tab == 0 ? UI::Btn::Pink : UI::Btn::White, tabRect(0).contains(pointer), true, 17, "ui/icon_menu.png");
    UI::button(target, tabRect(1), "Orders", tab == 1 ? UI::Btn::Pink : UI::Btn::White, tabRect(1).contains(pointer), true, 17, "ui/icon_orders.png");

    float y0 = rect.position.y + 100.f;
    if (tab == 0)
    {
        const auto& items = OrderBook::menuItems();
        float cw = 300.f, ch = 200.f, gx = 20.f, gy = 18.f;
        float x0 = rect.position.x + (rect.size.x - (cw * 3.f + gx * 2.f)) / 2.f;
        for (std::size_t i = 0; i < items.size(); ++i)
        {
            const ItemInfo& info = OrderBook::itemInfo(items[i]);
            sf::Vector2f p(x0 + (cw + gx) * static_cast<float>(i % 3), y0 + (ch + gy) * static_cast<float>(i / 3));
            UI::roundRect(target, p, sf::Vector2f(cw, ch), 18.f, sf::Color::White, UI::ink, 3.f);
            UI::roundRect(target, p + sf::Vector2f(10.f, 10.f), sf::Vector2f(86.f, 86.f), 14.f, UI::pinkLight);
            Assets::drawFit(target, info.icon, p + sf::Vector2f(14.f, 14.f), sf::Vector2f(78.f, 78.f), false);
            UI::text(target, info.name, p + sf::Vector2f(108.f, 16.f), 21, UI::ink);
            UI::pill(target, std::to_string(info.price), p + sf::Vector2f(150.f, 64.f), 15, sf::Color(255, 226, 120), UI::ink, "ui/coin.png");
            std::vector<std::string> lines = UI::wrap(info.recipe, 13, cw - 28.f, false);
            for (std::size_t l = 0; l < lines.size() && l < 4; ++l)
                UI::text(target, lines[l], p + sf::Vector2f(14.f, 108.f + 19.f * static_cast<float>(l)), 13, UI::brown, UI::Align::Left, false);
        }
        UI::textCentered(target, "Customers order 1-4 different things at once. Hot cookies = microwave, cold cookies = straight from the box.",
                         sf::Vector2f(rect.position.x + rect.size.x / 2.f, rect.position.y + rect.size.y - 28.f), 13, UI::pinkDark, false);
        return;
    }

    // live orders
    std::vector<const Customer*> list;
    for (const Customer& c : ctx.cafe.allCustomers())
        if (c.state != CState::Leaving && c.state != CState::Eating) list.push_back(&c);
    if (list.empty())
    {
        UI::textCentered(target, "No orders right now - customers will arrive soon!", rect.position + rect.size / 2.f, 20, UI::brown, false);
        return;
    }
    for (std::size_t i = 0; i < list.size(); i++)
        for (std::size_t j = i + 1; j < list.size(); j++)
            if (list[j]->patience < list[i]->patience)
                std::swap(list[i], list[j]);
    float rh = 62.f;
    for (std::size_t i = 0; i < list.size() && i < 7; ++i)
    {
        const Customer& c = *list[i];
        sf::Vector2f p(rect.position.x + 30.f, y0 + (rh + 6.f) * static_cast<float>(i));
        sf::Vector2f sz(rect.size.x - 60.f, rh);
        UI::roundRect(target, p, sz, 16.f, sf::Color::White, UI::ink, 2.f);
        Assets::drawCrop(target, c.sprite(), sf::IntRect(sf::Vector2i(10, 0), sf::Vector2i(100, 100)), p + sf::Vector2f(8.f, 5.f), sf::Vector2f(52.f, 52.f));
        std::string where = c.state == CState::InQueue ? "At the counter" : "Table " + std::to_string(c.seat / 2 + 1);
        UI::text(target, where, p + sf::Vector2f(72.f, 8.f), 16, UI::ink);
        std::string sub = c.state == CState::InQueue ? "Click them to take the order" : (c.cat >= 0 ? "With " + CatCatalog::breeds()[static_cast<std::size_t>(ctx.cafe.allCats()[static_cast<std::size_t>(c.cat)].breed)].name : "No cat today");
        UI::text(target, sub, p + sf::Vector2f(72.f, 32.f), 12, UI::brown, UI::Align::Left, false);
        for (std::size_t l = 0; l < c.order.lines.size(); ++l)
        {
            const OrderLine& line = c.order.lines[l];
            sf::Vector2f ip(p.x + 330.f + 76.f * static_cast<float>(l), p.y + 24.f);
            Assets::drawAnchor(target, OrderBook::itemInfo(line.kind).icon, ip, 36.f, 0.5f, 0.5f, false, line.delivered ? sf::Color(255, 255, 255, 90) : sf::Color::White);
            UI::textCentered(target, OrderBook::itemInfo(line.kind).name, ip + sf::Vector2f(0.f, 27.f), 11, line.delivered ? sf::Color(170, 150, 150) : UI::ink, false);
            if (line.delivered) Assets::drawAnchor(target, "ui/check.png", ip, 24.f, 0.5f, 0.5f);
        }
        float frac = std::clamp(c.fraction(), 0.f, 1.f);
        float remainingSec = std::max(0.f, c.patience);
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1) << remainingSec << "s";
        bool urgent = frac < 0.25f;
        sf::Color timeColor = urgent ? sf::Color(220, 60, 60) : UI::ink;
        UI::bar(target, p + sf::Vector2f(sz.x - 205.f, 24.f), sf::Vector2f(124.f, 14.f), frac, UI::patienceColor(frac), sf::Color(220, 200, 205));
        UI::text(target, oss.str(), p + sf::Vector2f(sz.x - 14.f, 20.f), 15, timeColor, UI::Align::Right);
    }
}

bool MenuPanel::clickContent(sf::Vector2f p)
{
    for (int i = 0; i < 2; ++i)
        if (tabRect(i).contains(p)) tab = i;
    return true;
}

// ------------------------------------------------------------------ Unified Shop

Slot CatalogPanel::slotAt(int row) const
{
    const Slot slots[7] = {Slot::Fryer, Slot::Microwave, Slot::Coffee, Slot::Lemonade,
                           Slot::Seating, Slot::Flooring, Slot::Theme};
    return slots[row];
}

sf::FloatRect CatalogPanel::rowRect(int row) const
{
    return sf::FloatRect(rect.position + sf::Vector2f(18.f, 64.f + 64.f * row),
                         sf::Vector2f(rect.size.x - 36.f, 58.f));
}

sf::FloatRect CatalogPanel::previousRect(int row) const
{
    sf::FloatRect r = rowRect(row);
    return sf::FloatRect(r.position + sf::Vector2f(664.f, 12.f), sf::Vector2f(36.f, 32.f));
}
sf::FloatRect CatalogPanel::nextRect(int row) const
{
    sf::FloatRect r = rowRect(row);
    return sf::FloatRect(r.position + sf::Vector2f(707.f, 12.f), sf::Vector2f(36.f, 32.f));
}
sf::FloatRect CatalogPanel::buyRect(int row) const
{
    sf::FloatRect r = rowRect(row);
    return sf::FloatRect(r.position + sf::Vector2f(762.f, 10.f), sf::Vector2f(184.f, 38.f));
}

void CatalogPanel::drawPreview(sf::RenderTarget& target, const CatalogItem& item, const sf::FloatRect& r) const
{
    UI::roundRect(target, r, 9.f, sf::Color(255, 230, 222), sf::Color(228, 178, 151), 1.f);
    if (item.slot == Slot::Flooring)
        Assets::drawCrop(target, item.preview, sf::IntRect(sf::Vector2i(380, 6), sf::Vector2i(260, 120)), r.position, r.size);
    else if (item.slot == Slot::Theme)
        Assets::drawCrop(target, item.preview, sf::IntRect(sf::Vector2i(260, 0), sf::Vector2i(330, 142)), r.position, r.size);
    else
        Assets::drawFit(target, item.preview, r.position + sf::Vector2f(2.f, 2.f), r.size - sf::Vector2f(4.f, 4.f), false);
}

void CatalogPanel::drawContent(sf::RenderTarget& target, sf::Vector2f pointer)
{
    UI::pill(target, std::to_string(ctx.cafe.progress.coins),
             rect.position + sf::Vector2f(rect.size.x - 120.f, 8.f),
             16, sf::Color(255, 226, 120), UI::ink, "ui/coin.png");
    UI::text(target, "APPLIANCES + AMBIENCE - choose an upgrade for each station",
             rect.position + sf::Vector2f(26.f, 27.f), 15, UI::brown);

    for (int row = 0; row < 7; ++row)
    {
        Slot slot = slotAt(row);
        std::vector<const CatalogItem*> items = Catalog::itemsFor(slot);
        if (items.empty()) continue;
        choice[row] = std::clamp(choice[row], 0, static_cast<int>(items.size()) - 1);
        const CatalogItem& item = *items[choice[row]];
        const CatalogItem& current = ctx.inv.current(slot);
        bool owned = ctx.inv.owns(item.id);
        bool equipped = ctx.inv.isEquipped(item.id);
        sf::FloatRect r = rowRect(row);
        UI::roundRect(target, r, 13.f,
                      row < 4 ? sf::Color(255, 245, 241) : sf::Color(248, 252, 241),
                      equipped ? sf::Color(128, 190, 126) : sf::Color(218, 175, 157),
                      equipped ? 2.2f : 1.2f);
        drawPreview(target, item, sf::FloatRect(r.position + sf::Vector2f(6.f, 5.f), sf::Vector2f(54.f, 48.f)));
        UI::text(target, Catalog::slotName(slot), r.position + sf::Vector2f(72.f, 8.f), 16, UI::ink);
        UI::text(target, "Using: " + current.name, r.position + sf::Vector2f(72.f, 32.f), 11, UI::brown, UI::Align::Left, false);
        UI::text(target, item.name, r.position + sf::Vector2f(330.f, 8.f), 15, UI::ink);
        UI::text(target, item.perk, r.position + sf::Vector2f(330.f, 32.f), 11, UI::pinkDark, UI::Align::Left, false);
        UI::button(target, previousRect(row), "<", UI::Btn::White, previousRect(row).contains(pointer), choice[row] > 0, 16);
        UI::button(target, nextRect(row), ">", UI::Btn::White, nextRect(row).contains(pointer), choice[row] + 1 < static_cast<int>(items.size()), 16);
        sf::FloatRect b = buyRect(row);
        if (equipped)
            UI::button(target, b, "In use", UI::Btn::Gold, false, false, 14, "ui/check.png");
        else if (owned)
            UI::button(target, b, "Equip", UI::Btn::Green, b.contains(pointer), true, 15);
        else if (ctx.cafe.progress.coins >= item.price)
            UI::button(target, b, "Buy " + std::to_string(item.price), UI::Btn::Pink, b.contains(pointer), true, 15, "ui/coin.png");
        else
            UI::button(target, b, "Need " + std::to_string(item.price - ctx.cafe.progress.coins) + " more", UI::Btn::Gray, false, false, 13);
    }
    UI::textCentered(target, "Every machine has one twin upgrade. Click either bay to use it.",
                     rect.position + sf::Vector2f(rect.size.x / 2.f, 531.f), 13, UI::brown, false);
}

bool CatalogPanel::clickContent(sf::Vector2f p)
{
    for (int row = 0; row < 7; ++row)
    {
        std::vector<const CatalogItem*> items = Catalog::itemsFor(slotAt(row));
        if (previousRect(row).contains(p))
        {
            if (choice[row] > 0) choice[row]--;
            return true;
        }
        if (nextRect(row).contains(p))
        {
            if (choice[row] + 1 < static_cast<int>(items.size())) choice[row]++;
            return true;
        }
        if (!buyRect(row).contains(p) || items.empty()) continue;
        const CatalogItem& item = *items[choice[row]];
        if (!ctx.inv.owns(item.id))
        {
            if (!ctx.inv.buy(item.id, ctx.cafe.progress.coins))
            {
                ctx.messages.onMessage("Not enough coins for " + item.name);
                return true;
            }
            ctx.inv.equip(item.id); // Buying automatically equips the upgrade.
            ctx.messages.onMessage("Upgraded! " + item.name);
        }
        else if (!ctx.inv.isEquipped(item.id))
        {
            ctx.inv.equip(item.id);
            ctx.messages.onMessage("Equipped " + item.name);
        }
        ctx.shop.onShopChanged();
        return true;
    }
    return true;
}
