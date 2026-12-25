// Customer arrivals, seating, order delivery and day rules.
#include "Cafe.hpp"
#include "Assets.hpp"
#include "Settings.hpp"
#include "SoundManager.hpp"
#include "UI.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>

Cafe::Cafe(Effects& effects)
    : fx(effects), pointer(-100.f, -100.f)
{
    dayTimeLeft = dayLength();
    for (std::size_t i = 0; i < CatCatalog::breeds().size(); ++i)
    {
        Cat cat;
        cat.breed = static_cast<int>(i);
        cat.pos = Cat::randomRestSpot();
        cat.wait = 1.f + static_cast<float>(std::rand() % 60) / 10.f;
        cats.push_back(cat);
    }
}

void Cafe::setMessageListener(MessageListener* listener) { messageListener = listener; }
bool Cafe::isShopClosed() const { return shopClosed; }
bool Cafe::dayIsOver() const { return dayTimeLeft <= 0.f; }
bool Cafe::targetReached() const { return earnedToday >= dayTarget(); }
void Cafe::setPointer(sf::Vector2f point) { pointer = point; }
int Cafe::queueLength() const { return static_cast<int>(queue.size()); }
int Cafe::xpNeeded() const { return 100 + 50 * (progress.level - 1); }
const std::vector<Cat>& Cafe::allCats() const { return cats; }
const std::vector<Customer>& Cafe::allCustomers() const { return customers; }

Customer* Cafe::find(int id)
{
    for (Customer& c : customers)
        if (c.id == id) return &c;
    return nullptr;
}

const Customer* Cafe::find(int id) const
{
    for (const Customer& c : customers)
        if (c.id == id) return &c;
    return nullptr;
}

int Cafe::freeSeats() const
{
    int n = 0;
    for (const Seat& s : seats)
        if (s.customer < 0) n++;
    return n;
}

bool Cafe::hasCustomerToServe() const
{
    for (const Customer& c : customers)
        if (c.state == CState::Waiting && c.order.remaining() > 0) return true;
    return false;
}

bool Cafe::hasCustomerAtCounter() const
{
    return !queue.empty();
}

ItemKind Cafe::firstNeededItem() const
{
    const Customer* best = nullptr;
    for (const Customer& c : customers)
        if (c.state == CState::Waiting && c.order.remaining() > 0 && (!best || c.patience < best->patience)) best = &c;
    if (!best) return ItemKind::None;
    for (const OrderLine& l : best->order.lines)
        if (!l.delivered) return l.kind;
    return ItemKind::None;
}

sf::Vector2f Cafe::headPos(const Customer& c) const
{
    // Order bubbles stay just above the head in both standing and seated poses.
    return sf::Vector2f(c.pos.x, c.pos.y - (c.isSeated() ? 112.f : 160.f));
}

sf::Vector2f Cafe::catSpot(int seat)
{
    return sf::Vector2f(Layout::seatX(seat) + ((seat % 2 == 0) ? 30.f : -30.f), Layout::tableTopY + 34.f);
}

int Cafe::pickLook() const
{
    for (int attempt = 0; attempt < 8; ++attempt)
    {
        int look = std::rand() % 8;
        bool used = false;
        for (const Customer& c : customers)
            if (c.look == look) used = true;
        if (!used) return look;
    }
    return std::rand() % 8;
}

float Cafe::spawnInterval() const
{
    // 1. the player level makes customers come faster
    float base = std::max(Settings::minBaseSpawnSeconds, Settings::baseSpawnSeconds - Settings::spawnFasterPerLevel * static_cast<float>(progress.level - 1));
    // 2. every new day makes them come a bit faster again
    float harder = std::max(Settings::spawnTimeFloor, 1.f - Settings::spawnFasterPerDay * static_cast<float>(progress.day - 1));
    return base * harder * (0.75f + static_cast<float>(std::rand() % 50) / 100.f);
}

float Cafe::patienceFactor() const
{
    return std::max(Settings::patienceFloor, 1.f - Settings::lessPatientPerDay * static_cast<float>(progress.day - 1));
}

float Cafe::waitTime() const
{
    return Settings::basePatience * (1.f + patienceBonus) * patienceFactor();
}

int Cafe::queueLimit() const
{
    return Settings::queueLimitFor(progress.day);
}

// ---------------------------------------------------------------- days

int Cafe::dayTarget() const
{
    return Settings::dayTargetFor(progress.day);
}

float Cafe::dayLength() const
{
    return Settings::dayLengthFor(progress.day);
}

// Empties the queue and frees all cafe seats.
void Cafe::clearCustomers()
{
    customers.clear();
    queue.clear();
    for (Seat& seat : seats)
    {
        seat.customer = -1;
        seat.cat = -1;
    }
    for (Cat& cat : cats)
        if (cat.customer >= 0) cat.release();
}

// Resets seating, today’s earnings and the remaining time.
// Reset long-term cafe progress when starting over from Day 1.
void Cafe::resetProgress()
{
    progress = Progress();
    clearCustomers();
    nextId = 1;
    clock = 0.f;
    for (Cat& cat : cats)
    {
        cat = Cat();
        cat.pos = Cat::randomRestSpot();
    }
    startDay();
}

void Cafe::startDay()
{
    clearCustomers();
    shopClosed = false;
    dayTimeLeft = dayLength();
    earnedToday = 0;
    spawnTimer = 1.5f;
}

void Cafe::closeShop()
{
    if (shopClosed)
    {
        return;
    }
    shopClosed = true;
    int angered = 0;
    for (std::size_t i = 0; i < customers.size(); ++i)
    {
        Customer& c = customers[i];
        if (c.state == CState::InQueue || c.state == CState::ToSeat || c.state == CState::Waiting)
        {
            leaveAngry(c, "Shop closed!");
            angered++;
        }
    }
    if (messageListener)
    {
        if (angered > 0)
        {
            messageListener->onMessage("Shop closed! " + std::to_string(angered) + " customer(s) left angry. Click Open Shop to reopen.");
        }
        else
        {
            messageListener->onMessage("Shop closed! Click Open Shop when you want customers again.");
        }
    }
}

void Cafe::openShop()
{
    if (!shopClosed)
    {
        return;
    }
    shopClosed = false;
    spawnTimer = 1.0f;
    if (messageListener)
    {
        messageListener->onMessage("Shop is now open! Customers are on their way.");
    }
}

// Creates a new ingredient using FoodFactory.
void Cafe::spawn()
{
    Customer c;
    c.id = nextId++;
    c.look = pickLook();
    c.pos = sf::Vector2f(Layout::entryX, Layout::feetY);
    c.target = c.pos;
    c.state = CState::InQueue;
    // later days make bigger orders more likely (it counts like a higher player level)
    c.order = OrderBook::randomOrder(progress.level + Settings::orderLevelBonusFor(progress.day));
    c.maxPatience = c.patience = Settings::queuePatience * patienceFactor();
    queue.push_back(c.id);
    customers.push_back(c);
}

void Cafe::gainXp(int amount)
{
    progress.xp += amount;
    while (progress.xp >= xpNeeded())
    {
        progress.xp -= xpNeeded();
        progress.level++;
        int reward = 50 + 25 * progress.level;
        progress.coins += reward;
        if (messageListener) messageListener->onMessage("LEVEL UP! You are now level " + std::to_string(progress.level) + "  (+" + std::to_string(reward) + " coins)");
        fx.text(sf::Vector2f(640.f, 120.f), "LEVEL " + std::to_string(progress.level) + "!", sf::Color(255, 226, 90), 46);
    }
}

void Cafe::addRating(float stars)
{
    progress.rating = std::clamp(progress.rating * 0.85f + stars * 0.15f, 1.f, 5.f);
}

void Cafe::takeOrder(Customer& c, std::string& msg)
{
    std::vector<int> free;
    for (int i = 0; i < Layout::seatCount; ++i)
        if (seats[i].customer < 0) free.push_back(i);
    if (free.empty())
    {
        msg = "All tables are full - serve someone first!";
        fx.text(c.pos + sf::Vector2f(0.f, -170.f), "No free table!", sf::Color(255, 120, 120), 18);
        return;
    }
    int seat = free[static_cast<std::size_t>(std::rand()) % free.size()];
    seats[seat].customer = c.id;
    queue.erase(std::remove(queue.begin(), queue.end(), c.id), queue.end());
    c.seat = seat;
    c.state = CState::ToSeat;
    // The customer walks to the *chair*, not in front of the dining table.
    // A small side offset and higher seated foot position match the furniture art.
    const float chairSide = (seat % 2 == 0) ? -14.f : 14.f;
    c.target = sf::Vector2f(Layout::seatX(seat) + chairSide, Layout::seatFeetY - 32.f);
    c.maxPatience = c.patience = waitTime();
    msg = "Order taken: " + c.order.summary() + ". Table " + std::to_string(seat / 2 + 1) + " is theirs!";
    fx.text(c.pos + sf::Vector2f(0.f, -170.f), "Order taken!", sf::Color(150, 235, 120), 20);
}

void Cafe::chooseCat(Customer& c)
{
    std::vector<int> free;
    for (std::size_t i = 0; i < cats.size(); ++i)
        if (cats[i].isFree()) free.push_back(static_cast<int>(i));
    if (free.empty()) return;
    int pick = free[static_cast<std::size_t>(std::rand()) % free.size()];
    Cat& cat = cats[static_cast<std::size_t>(pick)];
    cat.customer = c.id;
    cat.seat = c.seat;
    cat.state = CatState::ToSeat;
    cat.setTarget(catSpot(c.seat));
    cat.timesChosen++;
    c.cat = pick;
    seats[c.seat].cat = pick;
}

void Cafe::catArrived(Cat& cat)
{
    Customer* c = find(cat.customer);
    if (!c || c->state == CState::Leaving) return;
    const CatBreed& breed = CatCatalog::breeds()[static_cast<std::size_t>(cat.breed)];
    float bonus = waitTime() * (breed.multiplier - 1.f);
    c->patience += bonus;
    c->maxPatience += bonus;
    c->catBonus = bonus;
    c->hasSeatedCat = true;
    c->petTimer = 0.f;
    fx.text(headPos(*c) + sf::Vector2f(0.f, -34.f), "+" + std::to_string(static_cast<int>(bonus + 0.5f)) + "s " + breed.name + "!", sf::Color(255, 180, 215), 20);
    fx.heart(cat.pos + sf::Vector2f(0.f, -46.f));
    fx.heart(cat.pos + sf::Vector2f(14.f, -52.f));
    SoundManager::instance().playMeow();     // a cute meow, once per cat arrival
    if (messageListener) messageListener->onMessage(breed.name + " joined the table: patience x" + std::to_string(breed.multiplier).substr(0, 4) + " (+" + std::to_string(static_cast<int>(bonus + 0.5f)) + "s)");
}

void Cafe::releaseSeat(Customer& c)
{
    if (c.seat >= 0)
    {
        seats[c.seat].customer = -1;
        seats[c.seat].cat = -1;
        c.seat = -1;
    }
    if (c.cat >= 0)
    {
        if (cats[static_cast<std::size_t>(c.cat)].customer == c.id) cats[static_cast<std::size_t>(c.cat)].release();
        c.cat = -1;
        c.hasSeatedCat = false;
    }
}

void Cafe::startLeaving(Customer& c)
{
    queue.erase(std::remove(queue.begin(), queue.end(), c.id), queue.end());
    releaseSeat(c);
    c.state = CState::Leaving;
    c.target = sf::Vector2f(Layout::entryX, Layout::feetY);
    c.onTable.clear();
}

void Cafe::leaveAngry(Customer& c, const std::string& reason)
{
    c.angry = true;
    c.angrySmokeTimer = 0.f;
    progress.walkedOut++;
    addRating(1.f);
    fx.text(headPos(c), reason, sf::Color(255, 110, 110), 24);
    fx.angrySmoke(headPos(c));
    SoundManager::instance().playAngry();
    if (messageListener)
    {
        if (reason == "Shop closed!")
        {
            messageListener->onMessage("A customer stormed out because the shop closed!");
        }
        else
        {
            messageListener->onMessage("A customer lost patience and left! Rating dropped.");
        }
    }
    startLeaving(c);
}

// Awards coins, XP and the appropriate customer reaction.
void Cafe::finishOrder(Customer& c)
{
    float frac = c.fraction();
    int base = c.order.total();
    float tipRate = std::clamp(frac * 0.5f + tipBonus, 0.f, 1.f);
    int tip = static_cast<int>(std::round(static_cast<float>(base) * tipRate));
    progress.coins += base + tip;
    earnedToday += base + tip;
    progress.served++;
    addRating(frac >= 0.5f ? 5.f : frac >= 0.25f ? 4.f : 3.f);
    c.state = CState::Eating;
    c.timer = 2.2f;
    c.eatSmokeTimer = 0.f;
    c.happy = true;
    SoundManager::instance().playGiggle();
    if (c.seat >= 0)
    {
        fx.eatSmoke(sf::Vector2f(Layout::seatX(c.seat), Layout::tableTopY + 24.f));
    }
    fx.coins(headPos(c) + sf::Vector2f(0.f, -10.f), base + tip);
    fx.text(headPos(c) + sf::Vector2f(0.f, 18.f), "Yum!", sf::Color(255, 190, 215), 22);
    fx.heart(headPos(c) + sf::Vector2f(-20.f, 40.f));
    fx.heart(headPos(c) + sf::Vector2f(20.f, 46.f));
    if (messageListener) messageListener->onMessage("Order complete! +" + std::to_string(base) + " coins" + (tip > 0 ? " and +" + std::to_string(tip) + " tip" : std::string()));
    gainXp(10 + 6 * static_cast<int>(c.order.lines.size()));
}

// Checks the served item against the customer’s active order.
void Cafe::deliver(Customer& c, std::unique_ptr<Food>& hand, sf::Vector2f from, std::string& msg)
{
    ItemKind kind = hand->orderKind();
    if (kind == ItemKind::None)
    {
        msg = "That is not finished yet: " + hand->status();
        return;
    }
    // This comparison invokes the overloaded Order::operator==.
    if (!(c.order == kind))
    {
        msg = "They did not order " + OrderBook::itemInfo(kind).name + (c.order.lines.empty() ? "" : " - they want: " + c.order.summary());
        fx.text(headPos(c) + sf::Vector2f(0.f, 14.f), "No thanks!", sf::Color(255, 130, 130), 18);
        return;
    }
    int index = c.order.findUndelivered(kind);
    c.order.lines[static_cast<std::size_t>(index)].delivered = true;
    c.onTable.push_back(kind);
    fx.fly(OrderBook::itemInfo(kind).icon, from, sf::Vector2f(Layout::seatX(c.seat), Layout::tableTopY + 26.f), 46.f);
    hand.reset();
    if (c.order.complete())
        finishOrder(c);
    else
        msg = "Served " + OrderBook::itemInfo(kind).name + " - " + std::to_string(c.order.remaining()) + " more to go";
}

bool Cafe::click(sf::Vector2f p, std::unique_ptr<Food>& hand, std::string& msg)
{
    Customer* hit = nullptr;
    for (Customer& c : customers)
    {
        if (c.state == CState::Leaving) continue;
        if (c.hitbox().contains(p) && (!hit || c.pos.y >= hit->pos.y)) hit = &c;
    }
    if (!hit) return false;

    switch (hit->state)
    {
    case CState::InQueue:
        takeOrder(*hit, msg);
        break;
    case CState::ToSeat:
        msg = "They are walking to their table - give them a second!";
        break;
    case CState::Waiting:
        if (hand)
            deliver(*hit, hand, p, msg);
        else
            msg = "They want: " + hit->order.summary() + " (" + std::to_string(hit->order.remaining()) + " left)";
        break;
    case CState::Eating:
        msg = "Enjoying their meal";
        break;
    default:
        break;
    }
    return true;
}

// Advances the state by the time elapsed since the previous frame.
void Cafe::update(float dt)
{
    clock += dt;
    dayTimeLeft -= dt;

    spawnTimer -= dt;
    int active = 0;
    for (const Customer& c : customers)
        if (c.state != CState::Leaving) active++;
    if (!shopClosed && spawnTimer <= 0.f && queueLength() < queueLimit() && active < Layout::seatCount + 2)
    {
        spawn();
        spawnTimer = spawnInterval();
    }
    else if (spawnTimer <= 0.f)
        spawnTimer = 1.f;

    for (Cat& cat : cats)
    {
        cat.update(dt);
        if (cat.arrived) catArrived(cat);
    }

    for (std::size_t i = 0; i < customers.size(); ++i)
    {
        Customer& c = customers[i];
        c.clock += dt;
        switch (c.state)
        {
        case CState::InQueue:
        {
            auto it = std::find(queue.begin(), queue.end(), c.id);
            int slot = static_cast<int>(it - queue.begin());
            c.target = sf::Vector2f(Layout::queueX(slot), Layout::feetY);
            c.walkTowardTarget(dt);
            c.patience -= dt;
            if (c.patience <= 0.f) leaveAngry(c);
            break;
        }
        case CState::ToSeat:
            c.walkTowardTarget(dt);
            if (!c.moving)
            {
                c.state = CState::Waiting;
                c.sitBlend = 0.f;
                chooseCat(c);
            }
            break;
        case CState::Waiting:
            c.sitBlend = std::min(1.f, c.sitBlend + dt * 3.5f);
            if (c.hasSeatedCat)
            {
                float prevPet = c.petTimer;
                c.petTimer += dt;
                if (static_cast<int>(prevPet / 2.8f) != static_cast<int>(c.petTimer / 2.8f) && c.cat >= 0)
                {
                    fx.heart(cats[static_cast<std::size_t>(c.cat)].pos + sf::Vector2f(0.f, -44.f));
                }
            }
            c.patience -= dt;
            if (c.patience <= 0.f) leaveAngry(c);
            break;
        case CState::Eating:
            c.sitBlend = std::min(1.f, c.sitBlend + dt * 3.5f);
            c.timer -= dt;
            c.eatSmokeTimer += dt;
            if (c.eatSmokeTimer >= 0.16f && c.seat >= 0)
            {
                c.eatSmokeTimer = 0.f;
                fx.eatSmoke(sf::Vector2f(Layout::seatX(c.seat), Layout::tableTopY + 24.f));
            }
            if (!c.onTable.empty() && c.timer < 1.5f)
            {
                std::size_t targetCount = static_cast<std::size_t>(std::max(0.f, std::ceil(c.timer / 0.55f)));
                while (c.onTable.size() > targetCount)
                {
                    c.onTable.pop_back();
                }
            }
            if (c.timer <= 0.f) startLeaving(c);
            break;
        case CState::Leaving:
            c.walkTowardTarget(dt);
            if (c.angry)
            {
                c.angrySmokeTimer += dt;
                if (c.angrySmokeTimer >= 0.18f)
                {
                    c.angrySmokeTimer = 0.f;
                    fx.angrySmoke(headPos(c));
                }
            }
            break;
        }
    }
    for (std::size_t i = 0; i < customers.size(); )
    {
        const Customer& customer = customers[i];
        bool finishedLeaving = customer.state == CState::Leaving && !customer.moving;
        bool atDoor = std::abs(customer.pos.x - Layout::entryX) < 2.f;
        if (finishedLeaving && atDoor) customers.erase(customers.begin() + i);
        else i++;
    }

}

// ---------------------------------------------------------------- drawing

