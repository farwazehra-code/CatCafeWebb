// Game input, state transitions, saving and restarts.
#include "Game.hpp"
#include "Assets.hpp"
#include "Layout.hpp"
#include "Settings.hpp"
#include "SaveGame.hpp"
#include "SoundManager.hpp"
#include "UI.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>

Game::Game()
    : window(sf::VideoMode({1280u, 720u}), "Meow and Mingle Cafe"),
      view(sf::FloatRect({0.f, 0.f}, {Layout::W, Layout::H})),
      cafe(fx),
      panelContext(cafe, inventory, *this, *this),
      catsPanel(panelContext),
      menuPanel(panelContext),
      shopPanel(panelContext),
      fryer(Layout::fryerPos, Layout::fryerSize),
      microwave(Layout::microPos, Layout::microSize),
      coffee(Layout::coffeePos, Layout::coffeeSize),
      lemonade(Layout::lemonPos, Layout::lemonSize),
      state(State::Title),
      lastMusicState(State::Title),
      toastTimer(0.f),
      clock(0.f),
      saveTimer(0.f),
      baristaHop(0.f),
      hasSave(false),
      confirmReset(false),
      finishedTarget(0),
      pointer(-100.f, -100.f)
{
    window.setFramerateLimit(60);
    UI::init();
    SoundManager::instance().init();
    updateView();

    // The base-class pointer array uses dynamic dispatch for all four machines.
    appliances[0] = &fryer;
    appliances[1] = &microwave;
    appliances[2] = &coffee;
    appliances[3] = &lemonade;

    pantry.emplace_back("Bun", "BUNS", Layout::pantryRect(0));
    pantry.emplace_back("Patty", "PATTIES", Layout::pantryRect(1));
    pantry.emplace_back("Cookie", "COOKIES", Layout::pantryRect(2));
    pantry.emplace_back("Mug", "MUGS", Layout::pantryRect(3));
    pantry.emplace_back("Glass", "GLASSES", Layout::pantryRect(4));
    pantry.emplace_back("Straw", "STRAWS", Layout::pantryRect(5));

    panels[0] = &catsPanel;
    panels[1] = &menuPanel;
    panels[2] = &shopPanel;

    cafe.setMessageListener(this);

    hasSave = SaveGame::exists();
    if (hasSave) load();
    applyLook();
}

void Game::onMessage(const std::string& text) { showToast(text); }
void Game::onShopChanged() { applyLook(); save(); }

Game::~Game()
{
    if (shouldSave()) save();
    SoundManager::instance().shutdown();
}

// ------------------------------------------------------------ setup / state

void Game::updateView()
{
    sf::Vector2u size = window.getSize();
    if (size.x == 0 || size.y == 0) return;
    float windowRatio = static_cast<float>(size.x) / static_cast<float>(size.y);
    float target = Layout::W / Layout::H;
    sf::FloatRect viewport({0.f, 0.f}, {1.f, 1.f});
    if (windowRatio > target)
    {
        float w = target / windowRatio;
        viewport = sf::FloatRect({(1.f - w) / 2.f, 0.f}, {w, 1.f});
    }
    else if (windowRatio < target)
    {
        float h = windowRatio / target;
        viewport = sf::FloatRect({0.f, (1.f - h) / 2.f}, {1.f, h});
    }
    view.setViewport(viewport);
    window.setView(view);
}

// Applies the purchased appliance and ambience upgrades.
void Game::applyLook()
{
    // Each purchased v2 upgrade opens two independent slots on its machine.
    const CatalogItem& f = inventory.current(Slot::Fryer);
    const CatalogItem& m = inventory.current(Slot::Microwave);
    const CatalogItem& c = inventory.current(Slot::Coffee);
    const CatalogItem& l = inventory.current(Slot::Lemonade);
    fryer.setUpgrade(f.key, f.value, f.capacity, f.burnMultiplier);
    microwave.setUpgrade(m.key, m.value, m.capacity, m.burnMultiplier);
    coffee.setUpgrade(c.key, c.value, c.capacity, c.burnMultiplier);
    lemonade.setUpgrade(l.key, l.value, l.capacity, l.burnMultiplier);
    cafe.seatStyle = inventory.current(Slot::Seating).key;
    floorId = inventory.current(Slot::Flooring).key;
    wallId = inventory.current(Slot::Theme).key;
    outfitId = inventory.current(Slot::Dress).key; // legacy apron, not an upgrade
    cafe.patienceBonus = inventory.patienceBonus();
    cafe.tipBonus = inventory.tipBonus();
}

// Stores the player progress and current upgrade choices.
void Game::save() const
{
    std::map<std::string, std::string> v;
    const Progress& p = cafe.progress;
    v["coins"] = std::to_string(p.coins);
    v["xp"] = std::to_string(p.xp);
    v["level"] = std::to_string(p.level);
    v["rating"] = std::to_string(p.rating);
    v["served"] = std::to_string(p.served);
    v["walkedOut"] = std::to_string(p.walkedOut);
    v["day"] = std::to_string(p.day);
    v["musicVolume"] = std::to_string(static_cast<int>(SoundManager::instance().getMusicVolume()));
    v["effectsVolume"] = std::to_string(static_cast<int>(SoundManager::instance().getEffectsVolume()));
    v["owned"] = inventory.serialize();
    for (Slot s : {Slot::Dress, Slot::Fryer, Slot::Microwave, Slot::Coffee, Slot::Lemonade, Slot::Seating, Slot::Flooring, Slot::Theme})
        v["eq_" + std::to_string(static_cast<int>(s))] = inventory.current(s).id;
    const auto& cats = cafe.allCats();
    for (std::size_t i = 0; i < cats.size(); ++i) v["cat_" + std::to_string(i)] = std::to_string(cats[i].timesChosen);
    SaveGame::write(v);
}

// Restores saved coins, level, shop choices and sound volumes.
void Game::load()
{
    std::map<std::string, std::string> v = SaveGame::read();
    Progress& p = cafe.progress;
    p.coins = std::max(0, SaveGame::number(v, "coins", p.coins));
    p.xp = std::max(0, SaveGame::number(v, "xp", p.xp));
    p.level = std::max(1, SaveGame::number(v, "level", p.level));
    p.served = SaveGame::number(v, "served", 0);
    p.walkedOut = SaveGame::number(v, "walkedOut", 0);
    p.day = std::max(1, SaveGame::number(v, "day", 1));
    SoundManager::instance().setMusicVolume(static_cast<float>(SaveGame::number(v, "musicVolume", static_cast<int>(SoundManager::instance().getMusicVolume()))));
    SoundManager::instance().setEffectsVolume(static_cast<float>(SaveGame::number(v, "effectsVolume", static_cast<int>(SoundManager::instance().getEffectsVolume()))));
    auto r = v.find("rating");
    if (r != v.end())
    {
        try { p.rating = std::clamp(std::stof(r->second), 1.f, 5.f); } catch (...) {}
    }
    auto o = v.find("owned");
    inventory.restore(o != v.end() ? o->second : "", v);
}

// Clears food, tools, all cooking bays and the holding shelf.
void Game::resetKitchen()
{
    hand.reset();
    counter.reset();
    for (PantryBox& box : pantry) box.reset();
    for (Appliance* appliance : appliances) appliance->reset();
}

// Restores starting coins and upgrades, then resets the cafe.
void Game::newGame()
{
    SaveGame::erase();
    cafe.resetProgress();
    inventory = Inventory();
    resetKitchen();
    hasSave = false;
    confirmReset = false;
    saveTimer = 0.f;
    toastTimer = 0.f;
    baristaHop = 0.f;
    applyLook();
    cafe.startDay();
    fx.clear();
}

bool Game::anyPanelOpen() const
{
    return catsPanel.isOpen() || menuPanel.isOpen() || shopPanel.isOpen();
}

void Game::closePanels()
{
    catsPanel.close();
    menuPanel.close();
    shopPanel.close();
}

void Game::showToast(const std::string& message)
{
    toast = message;
    toastTimer = 4.f;
}

// ------------------------------------------------------------ layout helpers

sf::FloatRect Game::navRect(int i) const
{
    float w = 228.f, g = 20.f;
    float total = w * 3.f + g * 2.f;
    return sf::FloatRect(sf::Vector2f(Layout::W / 2.f - total / 2.f + (w + g) * static_cast<float>(i), Layout::navY + 8.f), sf::Vector2f(w, 54.f));
}

sf::FloatRect Game::coinRect() const { return sf::FloatRect(sf::Vector2f(14.f, 8.f), sf::Vector2f(168.f, 38.f)); }
sf::FloatRect Game::plusRect() const { return sf::FloatRect(sf::Vector2f(148.f, 11.f), sf::Vector2f(32.f, 32.f)); }
sf::FloatRect Game::pauseRect() const { return sf::FloatRect(sf::Vector2f(Layout::W - 54.f, 6.f), sf::Vector2f(42.f, 42.f)); }
sf::FloatRect Game::closeShopRect() const { return sf::FloatRect(sf::Vector2f(Layout::W - 160.f, 58.f), sf::Vector2f(148.f, 36.f)); }

sf::FloatRect Game::titleButton(int i) const
{
    return sf::FloatRect(sf::Vector2f(Layout::W / 2.f - 140.f, 380.f + 60.f * static_cast<float>(i)), sf::Vector2f(280.f, 52.f));
}

// the big buttons on the Day Start / Day End / Game Over cards
sf::FloatRect Game::dayButton(int i) const
{
    return sf::FloatRect(sf::Vector2f(Layout::W / 2.f - 150.f, 410.f + 66.f * static_cast<float>(i)), sf::Vector2f(300.f, 54.f));
}

sf::FloatRect Game::backButton() const
{
    return sf::FloatRect(sf::Vector2f(Layout::W / 2.f - 140.f, 560.f), sf::Vector2f(280.f, 52.f));
}

sf::FloatRect Game::pauseButton(int i) const
{
    return sf::FloatRect(sf::Vector2f(Layout::W / 2.f - 150.f, 250.f + 66.f * static_cast<float>(i)), sf::Vector2f(300.f, 54.f));
}

bool Game::overBarista(sf::Vector2f p) const
{
    return sf::FloatRect(sf::Vector2f(26.f, 396.f), sf::Vector2f(124.f, 186.f)).contains(p);
}

// ------------------------------------------------------------ days

bool Game::shouldSave() const
{
    // never save from the menus or after losing (a lost game is gone for good)
    return state == State::Playing || state == State::Paused || state == State::DayStart || state == State::DayEnd;
}

// Looks at the game state and decides what the music should do.
// It only acts when the state CHANGED, so the song is never restarted by accident.
void Game::updateMusic()
{
    if (state == lastMusicState)
    {
        return;
    }
    lastMusicState = state;

    if (state == State::Playing)
    {
        SoundManager::instance().setMusicQuiet(false);
        SoundManager::instance().playMusic();            // starts it, or continues it after the pause menu
    }
    else if (state == State::Paused)
    {
        SoundManager::instance().pauseMusic();
    }
    else if (state == State::DayStart || state == State::DayEnd)
    {
        SoundManager::instance().setMusicQuiet(true);    // keeps playing, but softer, behind the cards
    }
    else
    {
        SoundManager::instance().stopMusic();            // Title, HowToPlay and GameOver are silent
    }
}

// The small - and + buttons on the pause screen
sf::FloatRect Game::volumeButton(int row, bool plus) const
{
    float y = 462.f + 44.f * static_cast<float>(row);
    float x = plus ? Layout::W / 2.f + 116.f : Layout::W / 2.f;
    return sf::FloatRect(sf::Vector2f(x, y), sf::Vector2f(34.f, 34.f));
}

// Returns true if the click was on one of the volume buttons
bool Game::clickVolume(sf::Vector2f p)
{
    for (int row = 0; row < 2; row++)
    {
        float change = 0.f;
        if (volumeButton(row, false).contains(p)) change = -Settings::volumeStep;
        if (volumeButton(row, true).contains(p)) change = Settings::volumeStep;
        if (change == 0.f)
        {
            continue;
        }
        if (row == 0)
        {
            SoundManager::instance().setMusicVolume(SoundManager::instance().getMusicVolume() + change);
        }
        else
        {
            SoundManager::instance().setEffectsVolume(SoundManager::instance().getEffectsVolume() + change);
            SoundManager::instance().playGiggle();       // a little preview so you can hear the new volume
        }
        return true;
    }
    return false;
}

// Starts a fresh day with clean ingredients and empty machines.
void Game::startDayScreen()
{
    cafe.startDay();
    fx.clear();
    resetKitchen();
    state = State::DayStart;
}

// Checks the daily goal and enters either the next-day or restart screen.
void Game::endDay()
{
    closePanels();
    cafe.clearCustomers();
    fx.clear();
    resetKitchen();
    if (cafe.targetReached())
    {
        finishedTarget = cafe.dayTarget();
        cafe.progress.day++;        // tomorrow is unlocked
        save();
        state = State::DayEnd;
    }
    else
    {
        SaveGame::erase();          // you lost: the save file is deleted
        hasSave = false;
        state = State::GameOver;
    }
}

// Sends a click to whichever pop-up window is open. Returns false when none is open.
bool Game::clickPanels(sf::Vector2f p)
{
    for (Panel* panel : panels)
        if (panel->isOpen())
        {
            panel->click(p);
            return true;
        }
    return false;
}

std::vector<std::string> Game::titleLabels() const
{
    std::vector<std::string> labels;
    labels.push_back(hasSave ? "Continue" : "Start");
    if (hasSave) labels.push_back("New Game");
    labels.push_back("How to Play");
    labels.push_back("Quit");
    return labels;
}

// ------------------------------------------------------------ main loop

void Game::run()
{
    sf::Clock timer;
    while (window.isOpen())
    {
        handleEvents();
        update(std::min(timer.restart().asSeconds(), 0.1f));
        render();
    }
}

void Game::handleEvents()
{
    while (const std::optional<sf::Event> event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            if (shouldSave()) save();
            Assets::clear();
            window.close();
        }
        else if (event->is<sf::Event::Resized>())
            updateView();
        else if (event->is<sf::Event::FocusLost>())
        {
            if (state == State::Playing) state = State::Paused;
        }
        else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
        {
            if (key->code == sf::Keyboard::Key::Escape || key->code == sf::Keyboard::Key::P)
            {
                if (anyPanelOpen()) closePanels();
                else if (state == State::Playing) state = State::Paused;
                else if (state == State::Paused) state = State::Playing;
            }
            else if (state == State::Playing)
            {
                switch (key->code)
                {
                case sf::Keyboard::Key::Num1: closePanels(); catsPanel.open(); break;
                case sf::Keyboard::Key::Num2: closePanels(); menuPanel.openTab(0); break;
                case sf::Keyboard::Key::Num3: closePanels(); shopPanel.open(); break;
                case sf::Keyboard::Key::Num4: closePanels(); shopPanel.open(); break;
                default: break;
                }
            }
        }
        else if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>())
        {
            sf::Vector2f p = window.mapPixelToCoords(click->position);
            if (click->button == sf::Mouse::Button::Left) leftClick(p);
            else if (click->button == sf::Mouse::Button::Right) rightClick();
        }
    }
}

void Game::rightClick()
{
    if (state == State::Playing && !anyPanelOpen() && hand)
    {
        hand.reset();
        showToast("Threw the item in the bin");
    }
}

// Uses the Appliance base class to handle a chosen bay.
void Game::clickAppliance(Appliance& appliance, sf::Vector2f clickPosition)
{
    // For a twin appliance the LEFT and RIGHT halves are separate chambers.
    // The base Appliance class implements the two timers; the subclass decides
    // which ingredient is accepted (runtime polymorphism).
    int bay = appliance.bayAt(clickPosition);
    appliance.selectBay(bay);
    if (hand)
    {
        if (appliance.putAt(hand, bay))
        {
            showToast(appliance.insertionMessage(bay));
        }
        else if (appliance.useToolAt(hand, bay))
            showToast("Straw added - lemonade ready to serve!");
        else
            showToast(appliance.rejectMessage());
        return;
    }
    if (appliance.canTakeAt(bay))
    {
        hand = appliance.takeAt(bay);
        if (hand) showToast("Picked up " + hand->status() + " from bay " + std::to_string(bay + 1));
    }
    else
        showToast(appliance.isEmpty() ? appliance.getLabel() + " is empty" :
             "Bay " + std::to_string(bay + 1) + " is empty or still cooking");
}

// Routes mouse input to customers, kitchen objects or menus.
void Game::leftClick(sf::Vector2f p)
{
    if (state == State::Title)
    {
        std::vector<std::string> labels = titleLabels();
        for (std::size_t i = 0; i < labels.size(); ++i)
        {
            if (!titleButton(static_cast<int>(i)).contains(p)) continue;
            const std::string& label = labels[i];
            if (label == "Start" || label == "Continue")
                startDayScreen();
            else if (label == "New Game")
            {
                newGame();
                startDayScreen();
            }
            else if (label == "How to Play")
                state = State::HowToPlay;
            else if (label == "Quit")
            {
                Assets::clear();
                window.close();
            }
        }
        return;
    }
    if (state == State::HowToPlay)
    {
        if (backButton().contains(p)) state = State::Title;
        return;
    }
    if (state == State::DayStart)
    {
        if (dayButton(0).contains(p))
        {
            state = State::Playing;
            showToast("Day " + std::to_string(cafe.progress.day) + ": earn " + std::to_string(cafe.dayTarget()) + " coins before time runs out!");
        }
        return;
    }
    if (state == State::DayEnd)
    {
        if (clickPanels(p)) return;                 // the shop is open: it handles the click
        if (dayButton(0).contains(p)) shopPanel.open();
        else if (dayButton(1).contains(p)) startDayScreen();   // Next Day
        return;
    }
    if (state == State::GameOver)
    {
        if (dayButton(0).contains(p))               // Try Again
        {
            newGame();
            startDayScreen();
        }
        else if (dayButton(1).contains(p))          // Main Menu
        {
            newGame();
            state = State::Title;
        }
        return;
    }
    if (state == State::Paused)
    {
        if (clickVolume(p)) return;
        if (pauseButton(0).contains(p)) { state = State::Playing; confirmReset = false; }
        else if (pauseButton(1).contains(p))
        {
            if (confirmReset)
            {
                newGame();
                startDayScreen();
                confirmReset = false;
            }
            else confirmReset = true;
        }
        else if (pauseButton(2).contains(p))
        {
            save();
            Assets::clear();
            window.close();
        }
        else confirmReset = false;
        return;
    }

    // modal windows swallow every click
    if (clickPanels(p)) return;

    if (pauseRect().contains(p)) { state = State::Paused; return; }
    if (closeShopRect().contains(p))
    {
        if (cafe.isShopClosed())
        {
            cafe.openShop();
        }
        else
        {
            cafe.closeShop();
        }
        return;
    }
    if (plusRect().contains(p) || coinRect().contains(p)) { shopPanel.open(); return; }
    for (int i = 0; i < 3; ++i)
        if (navRect(i).contains(p))
        {
            if (i == 0) catsPanel.open();
            else if (i == 1) menuPanel.openTab(0);
            else shopPanel.open();
            return;
        }

    // dining room: customers
    std::string msg;
    if (cafe.click(p, hand, msg))
    {
        if (!msg.empty()) showToast(msg);
        baristaHop = 0.35f;
        return;
    }

    // kitchen
    if (Layout::binRect.contains(p))
    {
        if (hand) { hand.reset(); showToast("Threw the item in the bin"); }
        else showToast("The bin - drop burnt food here (or right-click anywhere)");
        return;
    }
    for (const PantryBox& box : pantry)
        if (box.contains(p))
        {
            if (hand) showToast("Your hands are full - put it somewhere first (or right-click to bin it)");
            else
            {
                hand = box.spawn();
                showToast("Picked up " + hand->status());
            }
            return;
        }
    std::string buttonMessage;
    if (coffee.pressButton(p, buttonMessage)) { showToast(buttonMessage); return; }
    if (lemonade.pressButton(p, buttonMessage)) { showToast(buttonMessage); return; }
    for (Appliance* appliance : appliances)
    {
        if (appliance->contains(p))
        {
            clickAppliance(*appliance, p);
            return;
        }
    }
    if (counter.contains(p))
    {
        std::string result = counter.handleClick(p, hand);
        if (!result.empty()) showToast(result);
        return;
    }
}

// Advances the state by the time elapsed since the previous frame.
void Game::update(float dt)
{
    updateMusic();
    clock += dt;
    pointer = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    for (Panel* panel : panels) panel->update(dt);
    toastTimer -= dt;
    baristaHop = std::max(0.f, baristaHop - dt);

    cafe.setPointer(pointer);
    for (Appliance* appliance : appliances) appliance->setPointer(pointer);

    // Keep updating in real time while the Orders tab in Menu & Orders is open
    bool liveOrdersOpen = menuPanel.isOpen() && menuPanel.currentTab() == 1;
    if (state != State::Playing || (anyPanelOpen() && !liveOrdersOpen))
    {
        return;
    }

    for (Appliance* appliance : appliances) appliance->update(dt);
    cafe.update(dt);
    if (cafe.dayIsOver())
    {
        endDay();
        return;
    }
    fx.update(dt);

    fryer.setGlow(hand && fryer.isEmpty() && fryer.accepts(*hand));
    microwave.setGlow(hand && microwave.isEmpty() && microwave.accepts(*hand));
    coffee.setGlow(hand && coffee.isEmpty() && coffee.accepts(*hand));
    lemonade.setGlow(hand && lemonade.isEmpty() && lemonade.accepts(*hand));

    saveTimer += dt;
    if (saveTimer > 20.f)
    {
        saveTimer = 0.f;
        save();
    }
}

std::string Game::hint() const
{
    if (hand)
    {
        if (hand->orderKind() != ItemKind::None) return "Holding " + hand->status() + " - click the customer who ordered it";
        const std::string& n = hand->getName();
        if (hand->isBurnt()) return "Burnt! Click the bin (or right-click) to throw it away";
        if (n == "Bun") return "A bun - put it on the burger plate (you need 2)";
        if (n == "Patty") return hand->isReady() ? "Fried patty - add it to the burger plate" : "Raw patty - put it in the fryer";
        if (n == "Mug") return "Empty mug - put it in the coffee machine, then pick CAPPUCCINO or LATTE";
        if (n == "Glass") return hand->isReady() ? "Lemonade needs a straw - grab one from STRAWS, then click the glass" : "Empty glass - put it under the lemonade machine";
        if (n == "Straw") return "Click a glass of lemonade to add the straw";
        if (n == "Cookie") return "Cookie - serve it cold, or microwave it for a HOT order";
        return "Click a customer to serve, or the shelf to park it";
    }
    if (cafe.isShopClosed()) return "Shop is closed - click Open Shop to welcome customers again";
    if (cafe.hasCustomerAtCounter() && cafe.freeSeats() > 0) return "Click a customer at the counter to take their order";
    if (cafe.hasCustomerToServe())
    {
        ItemKind k = cafe.firstNeededItem();
        if (k != ItemKind::None) return "Next up: " + OrderBook::itemInfo(k).name + " - " + OrderBook::itemInfo(k).recipe;
    }
    if (cafe.hasCustomerAtCounter()) return "All tables are full - serve a customer first";
    return "Waiting for customers... take a look in the Shop!";
}

// ------------------------------------------------------------ drawing

