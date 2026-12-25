#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <vector>
#include "Cat.hpp"
#include "Customer.hpp"
#include "Effects.hpp"
#include "Food.hpp"
#include "Layout.hpp"
#include "GameEvents.hpp"

class Progress
{
public:
    int coins = 250;
    int xp = 0;
    int level = 1;
    float rating = 4.0f;
    int served = 0;       // customers fully served
    int walkedOut = 0;    // customers who lost patience
    int day = 1;          // which day of the cafe we are on
};

// The dining room: spawns customers, queue, table seating, cats, patience, payment.
class Cafe
{
private:
    class Seat
{
public:
        int customer = -1;
        int cat = -1;
    };

    Effects& fx;
    std::vector<Cat> cats;
    std::vector<Customer> customers;
    std::vector<int> queue;           // customer ids, front first
    Seat seats[Layout::seatCount];
    int nextId = 1;
    float spawnTimer = 1.5f;
    float clock = 0.f;
    sf::Vector2f pointer;
    bool shopClosed = false;

    Customer* find(int id);
    const Customer* find(int id) const;
    int pickLook() const;
    float spawnInterval() const;
    float patienceFactor() const;     // 1.0 on day 1, smaller every day (customers get less patient)
    float waitTime() const;           // how long a seated customer waits for food
    void spawn();
    void takeOrder(Customer& c, std::string& msg);
    void deliver(Customer& c, std::unique_ptr<Food>& hand, sf::Vector2f from, std::string& msg);
    void finishOrder(Customer& c);
    void leaveAngry(Customer& c, const std::string& reason = "Too slow!");
    void startLeaving(Customer& c);
    void releaseSeat(Customer& c);
    void chooseCat(Customer& c);
    void catArrived(Cat& cat);
    void gainXp(int amount);
    void addRating(float stars);
    sf::Vector2f headPos(const Customer& c) const;
    static sf::Vector2f catSpot(int seat);

    void drawCat(sf::RenderTarget& target, const Cat& cat) const;
    void drawCustomer(sf::RenderTarget& target, const Customer& c) const;
    void drawCatOverlay(sf::RenderTarget& target, const Cat& cat) const;
    void drawOverlay(sf::RenderTarget& target, const Customer& c) const;

public:
    Progress progress;
    std::string seatStyle = "wood";
    float patienceBonus = 0.f;        // +0.10 = customers wait 10% longer (from ambience upgrades)
    float tipBonus = 0.f;             // +0.05 = 5% extra tips (from outfits)
    MessageListener* messageListener = nullptr;

    // ---- days ----------------------------------------------------------
    // Every day has a time limit and a coin goal. Each new day the goal is higher,
    // customers arrive faster and are a little less patient.
    float dayTimeLeft = 0.f;          // seconds left today
    int earnedToday = 0;              // coins earned from orders today

    explicit Cafe(Effects& effects);
    void setMessageListener(MessageListener* listener);

    int dayTarget() const;            // coins you must earn today
    float dayLength() const;          // how many seconds one day lasts
    int queueLimit() const;           // how many customers may wait in the queue today (grows with the day)
    void clearCustomers();            // sends every customer home (and the cats back to nap)
    void startDay();
    void resetProgress();                  // empties the cafe and resets the clock + earnings
    void closeShop();                 // closes shop: waiting & seated customers get angry and leave
    void openShop();                  // reopens shop so customers arrive again
    bool isShopClosed() const;
    bool dayIsOver() const;
    bool targetReached() const;

    void update(float dt);
    // Returns true when the click hit a customer; msg gets the feedback line.
    bool click(sf::Vector2f p, std::unique_ptr<Food>& hand, std::string& msg);
    void setPointer(sf::Vector2f p);
    void drawBack(sf::RenderTarget& target) const;   // decorations behind everybody
    void draw(sf::RenderTarget& target) const;       // tables, customers, cats, bubbles

    int queueLength() const;
    int freeSeats() const;
    int xpNeeded() const;
    const std::vector<Cat>& allCats() const;
    const std::vector<Customer>& allCustomers() const;
    bool hasCustomerToServe() const;
    bool hasCustomerAtCounter() const;
    // The kind of dish the (first) waiting customer still needs - used for hints.
    ItemKind firstNeededItem() const;
};
