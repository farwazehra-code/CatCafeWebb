#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Cafe.hpp"
#include "Catalog.hpp"
#include "GameEvents.hpp"

// Shared by all pop-up windows.
class PanelContext
{
public:
    Cafe& cafe;
    Inventory& inv;
    MessageListener& messages;
    ShopListener& shop;

    PanelContext(Cafe& room, Inventory& inventory, MessageListener& receiver,
                 ShopListener& shopReceiver);
};

class Panel
{
protected:
    PanelContext& ctx;
    bool opened = false;
    float anim = 0.f;
    sf::FloatRect rect = sf::FloatRect(sf::Vector2f(140.f, 78.f), sf::Vector2f(1000.f, 560.f));

    sf::FloatRect closeRect() const;
    virtual void drawContent(sf::RenderTarget& target, sf::Vector2f pointer) = 0;
    virtual bool clickContent(sf::Vector2f p) = 0;
    virtual std::string title() const = 0;

public:
    explicit Panel(PanelContext& context);
    virtual ~Panel();
    virtual void open();
    void close();
    bool isOpen() const;
    bool isVisible() const;
    void update(float dt);
    void draw(sf::RenderTarget& target, sf::Vector2f pointer);
    // Returns true if the click was consumed (always, while open).
    bool click(sf::Vector2f p);
    virtual void wheel(float);
};

class CatsPanel : public Panel
{
protected:
    void drawContent(sf::RenderTarget& target, sf::Vector2f pointer) override;
    bool clickContent(sf::Vector2f p) override;
    std::string title() const override;

public:
    explicit CatsPanel(PanelContext& c);
};

// "Menu" tab = what you can make and how; "Orders" tab = live tickets of every customer.
class MenuPanel : public Panel
{
private:
    int tab = 0;
    sf::FloatRect tabRect(int i) const;

protected:
    void drawContent(sf::RenderTarget& target, sf::Vector2f pointer) override;
    bool clickContent(sf::Vector2f p) override;
    std::string title() const override;

public:
    explicit MenuPanel(PanelContext& c);
    void openTab(int t);
    int currentTab() const;
};

// One unified shop screen: all four appliances AND all three ambience upgrades.
// Outfits are intentionally excluded. All upgrades are shown on the same page.
class CatalogPanel : public Panel
{
private:
    int choice[7] = {1, 1, 1, 1, 1, 1, 1};
    Slot slotAt(int row) const;
    sf::FloatRect rowRect(int row) const;
    sf::FloatRect previousRect(int row) const;
    sf::FloatRect nextRect(int row) const;
    sf::FloatRect buyRect(int row) const;
    void drawPreview(sf::RenderTarget& target, const CatalogItem& item, const sf::FloatRect& r) const;

protected:
    void drawContent(sf::RenderTarget& target, sf::Vector2f pointer) override;
    bool clickContent(sf::Vector2f p) override;
    std::string title() const override;

public:
    explicit CatalogPanel(PanelContext& c);
};
