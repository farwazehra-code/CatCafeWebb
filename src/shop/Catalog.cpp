// Shop products, upgrade prices and purchased inventory.
#include "Catalog.hpp"
#include <sstream>

// The prices and names of all shop upgrades are in this one file.
std::string Catalog::percent(float number)
{
    return std::to_string(static_cast<int>(number * 100.f + 0.5f));
}

// Each machine has its original model plus exactly one paid, two-bay upgrade.
// Both bays can hold food at the same time, and each bay has its own timer.
void Catalog::addKitchen(std::vector<CatalogItem>& items, Slot slot, const std::string& id,
                         const std::string& classicName, const std::string& upgradeName,
                         int upgradePrice)
{
    items.push_back({id + "_v1", slot, classicName, "1 cooking bay", 0,
                     "sprites/" + id + ".png", id, 1.f, 1, 1.f});
    items.push_back({id + "_v2", slot, upgradeName,
                     "2 independent bays + 20% faster + longer burn grace",
                     upgradePrice, "sprites/" + id + "_v2.png",
                     id + "_v2", 1.2f, 2, 1.5f});
}

void Catalog::addAmbience(std::vector<CatalogItem>& items, Slot slot,
                          const std::string& id, const std::string& name,
                          int price, float bonus, const std::string& image)
{
    std::string prefix = "wall_";
    if (slot == Slot::Seating) prefix = "seat_";
    else if (slot == Slot::Flooring) prefix = "floor_";
    std::string perk = "The original look";
    if (bonus > 0.f) perk = "Customers wait +" + percent(bonus) + "% longer";
    items.push_back({prefix + id, slot, name, perk, price, image, id, bonus});
}

std::vector<CatalogItem> Catalog::build()
{
    std::vector<CatalogItem> items;
    // Keep the default apron for compatibility with older save files.
    items.push_back({"apron", Slot::Dress, "Cafe Apron", "Default outfit", 0,
                     "chars/barista_apron.png", "apron", 0.f});

    // One upgrade for each of the four appliances; all upgrades have two bays.
    addKitchen(items, Slot::Fryer, "fryer", "Classic Fryer", "Twin Mint Fryer", 300);
    addKitchen(items, Slot::Microwave, "microwave", "Classic Microwave", "Twin Microwave", 250);
    addKitchen(items, Slot::Coffee, "coffee_machine", "Classic Coffee", "Dual Rose Espresso", 300);
    addKitchen(items, Slot::Lemonade, "lemonade_machine", "Classic Lemonade", "Dual Berry Lemonade", 300);

    // Tables, flooring, and wall themes.
    addAmbience(items, Slot::Seating, "wood", "Cozy Wood", 0, 0.f, "env/seat_wood_table.png");
    addAmbience(items, Slot::Seating, "picnic", "Strawberry Picnic", 300, 0.04f, "env/seat_picnic_table.png");
    addAmbience(items, Slot::Seating, "mint", "Mint Bistro", 400, 0.05f, "env/seat_mint_table.png");
    addAmbience(items, Slot::Seating, "lavender", "Velvet Lavender", 550, 0.06f, "env/seat_lavender_table.png");
    addAmbience(items, Slot::Flooring, "rosewood", "Rosewood Planks", 0, 0.f, "env/floor_rosewood.png");
    addAmbience(items, Slot::Flooring, "checker", "Pink Checker", 200, 0.03f, "env/floor_checker.png");
    addAmbience(items, Slot::Flooring, "honey", "Honey Parquet", 300, 0.04f, "env/floor_honey.png");
    addAmbience(items, Slot::Flooring, "cloud", "Cloud Carpet", 450, 0.05f, "env/floor_cloud.png");
    addAmbience(items, Slot::Theme, "strawberry", "Strawberry Pop", 0, 0.f, "env/wall_strawberry.png");
    addAmbience(items, Slot::Theme, "mint", "Mint Garden", 250, 0.03f, "env/wall_mint.png");
    addAmbience(items, Slot::Theme, "sunny", "Sunny Stripes", 350, 0.04f, "env/wall_sunny.png");
    addAmbience(items, Slot::Theme, "midnight", "Midnight Stars", 500, 0.06f, "env/wall_midnight.png");
    return items;
}

const std::vector<CatalogItem>& Catalog::all()
{
    static const std::vector<CatalogItem> items = build();
    return items;
}

const CatalogItem* Catalog::findItem(const std::string& id)
{
    for (const CatalogItem& item : Catalog::all())
        if (item.id == id) return &item;
    return nullptr;
}

std::vector<const CatalogItem*> Catalog::itemsFor(Slot slot)
{
    std::vector<const CatalogItem*> result;
    for (const CatalogItem& item : Catalog::all())
        if (item.slot == slot) result.push_back(&item);
    return result;
}

Category Catalog::categoryOf(Slot slot)
{
    if (slot == Slot::Dress) return Category::Dress;
    if (slot == Slot::Seating || slot == Slot::Flooring || slot == Slot::Theme) return Category::Ambience;
    return Category::Kitchen;
}

std::string Catalog::slotName(Slot slot)
{
    switch (slot)
    {
    case Slot::Dress: return "Outfits";
    case Slot::Fryer: return "Fryer";
    case Slot::Microwave: return "Microwave";
    case Slot::Coffee: return "Coffee";
    case Slot::Lemonade: return "Lemonade";
    case Slot::Seating: return "Seating";
    case Slot::Flooring: return "Flooring";
    default: return "Theme";
    }
}

Inventory::Inventory()
{
    const Slot defaultSlots[] = {Slot::Dress, Slot::Fryer, Slot::Microwave, Slot::Coffee,
                                 Slot::Lemonade, Slot::Seating, Slot::Flooring, Slot::Theme};
    for (Slot s : defaultSlots)
    {
        const CatalogItem* first = Catalog::itemsFor(s).front();   // price 0 default
        owned.insert(first->id);
        equipped[static_cast<int>(s)] = first->id;
    }
}

bool Inventory::owns(const std::string& id) const
{
    return owned.count(id) > 0;
}

bool Inventory::isEquipped(const std::string& id) const
{
    for (const auto& pair : equipped)
        if (pair.second == id) return true;
    return false;
}

const CatalogItem& Inventory::current(Slot slot) const
{
    return *Catalog::findItem(equipped.at(static_cast<int>(slot)));
}

bool Inventory::buy(const std::string& id, int& coins)
{
    const CatalogItem* item = Catalog::findItem(id);
    if (!item || owns(id) || coins < item->price) return false;
    coins -= item->price;
    owned.insert(id);
    return true;
}

bool Inventory::equip(const std::string& id)
{
    const CatalogItem* item = Catalog::findItem(id);
    if (!item || !owns(id)) return false;
    equipped[static_cast<int>(item->slot)] = id;
    return true;
}

float Inventory::tipBonus() const
{
    return current(Slot::Dress).value;
}

float Inventory::patienceBonus() const
{
    return current(Slot::Seating).value + current(Slot::Flooring).value + current(Slot::Theme).value;
}

std::string Inventory::serialize() const
{
    std::string s;
    for (const std::string& id : owned)
    {
        if (!s.empty()) s += ",";
        s += id;
    }
    return s;
}

void Inventory::restore(const std::string& ownedList, const std::map<std::string, std::string>& values)
{
    std::stringstream ss(ownedList);
    std::string id;
    while (std::getline(ss, id, ','))
    {
        // Older saves may contain a v3 upgrade. It is now the single v2 upgrade.
        if (id == "fryer_v3") id = "fryer_v2";
        else if (id == "microwave_v3") id = "microwave_v2";
        else if (id == "coffee_machine_v3") id = "coffee_machine_v2";
        else if (id == "lemonade_machine_v3") id = "lemonade_machine_v2";
        if (Catalog::findItem(id)) owned.insert(id);
    }
    const Slot defaultSlots[] = {Slot::Dress, Slot::Fryer, Slot::Microwave, Slot::Coffee,
                                 Slot::Lemonade, Slot::Seating, Slot::Flooring, Slot::Theme};
    for (Slot s : defaultSlots)
    {
        auto it = values.find("eq_" + std::to_string(static_cast<int>(s)));
        if (it == values.end()) continue;
        std::string chosen = it->second;
        if (chosen == "fryer_v3") chosen = "fryer_v2";
        else if (chosen == "microwave_v3") chosen = "microwave_v2";
        else if (chosen == "coffee_machine_v3") chosen = "coffee_machine_v2";
        else if (chosen == "lemonade_machine_v3") chosen = "lemonade_machine_v2";
        const CatalogItem* item = Catalog::findItem(chosen);
        if (item && owns(chosen) && item->slot == s)
            equipped[static_cast<int>(s)] = chosen;
    }
}

int Inventory::ownedCount() const
{
    return static_cast<int>(owned.size());
}
