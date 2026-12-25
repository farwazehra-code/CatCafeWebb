#pragma once
#include <map>
#include <set>
#include <string>
#include <vector>

// Everything that can be bought in the Shop and equipped from there too.
enum class Slot { Dress, Fryer, Microwave, Coffee, Lemonade, Seating, Flooring, Theme };

enum class Category { Dress, Kitchen, Ambience };

class CatalogItem
{
public:
    std::string id;       // unique, saved in the save file
    Slot slot;
    std::string name;
    std::string perk;     // one-line effect shown on the card
    int price;            // 0 = owned from the start
    std::string preview;  // image used on cards (relative to assets/)
    std::string key;      // what the game needs: sprite name / style id
    float value;          // speed multiplier, tip fraction or patience fraction (depends on slot)
    int capacity = 1;     // actual independent cooking slots: 1 or 2
    float burnMultiplier = 1.f;  // upgraded fryer/microwave: longer after-ready grace
};







class Inventory
{
private:
    std::set<std::string> owned;
    std::map<int, std::string> equipped;

public:
    Inventory();
    bool owns(const std::string& id) const;
    bool isEquipped(const std::string& id) const;
    const CatalogItem& current(Slot slot) const;
    bool buy(const std::string& id, int& coins);        // false when not enough coins / already owned
    bool equip(const std::string& id);                  // false when not owned
    float tipBonus() const;                             // from the outfit
    float patienceBonus() const;                        // seating + flooring + theme
    int ownedCount() const;

    std::string serialize() const;                      // "id,id,id"
    void restore(const std::string& ownedList, const std::map<std::string, std::string>& values);
};

// Owns the fixed list of available shop upgrades.
class Catalog
{
private:
    static std::vector<CatalogItem> build();
    static std::string percent(float number);
    static void addKitchen(std::vector<CatalogItem>& items, Slot slot, const std::string& id,
                           const std::string& classicName, const std::string& upgradeName,
                           int upgradePrice);
    static void addAmbience(std::vector<CatalogItem>& items, Slot slot,
                            const std::string& id, const std::string& name,
                            int price, float bonus, const std::string& image);

public:
    static const std::vector<CatalogItem>& all();
    static const CatalogItem* findItem(const std::string& id);
    static std::vector<const CatalogItem*> itemsFor(Slot slot);
    static Category categoryOf(Slot slot);
    static std::string slotName(Slot slot);
};
