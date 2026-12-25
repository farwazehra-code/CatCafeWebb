// Construction of each concrete Food subclass.
#include "FoodFactory.hpp"
#include "Food.hpp"
#include "Bun.hpp"
#include "Patty.hpp"
#include "Cookie.hpp"
#include "Mug.hpp"
#include "Glass.hpp"
#include "Straw.hpp"

std::unique_ptr<Food> FoodFactory::create(const std::string& name)
{
    if (name == "Bun") return std::make_unique<Bun>();
    if (name == "Patty") return std::make_unique<Patty>();
    if (name == "Cookie") return std::make_unique<Cookie>();
    if (name == "Mug") return std::make_unique<Mug>();
    if (name == "Glass") return std::make_unique<Glass>();
    if (name == "Straw") return std::make_unique<Straw>();
    return nullptr;
}
