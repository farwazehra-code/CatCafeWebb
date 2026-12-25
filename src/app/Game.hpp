#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <vector>
#include "Cafe.hpp"
#include "Catalog.hpp"
#include "CoffeeMachine.hpp"
#include "Counter.hpp"
#include "Effects.hpp"
#include "Food.hpp"
#include "Fryer.hpp"
#include "LemonadeMachine.hpp"
#include "Microwave.hpp"
#include "Panels.hpp"
#include "PantryBox.hpp"
#include "GameEvents.hpp"

class Game : public MessageListener, public ShopListener
{
private:
    // Title      = main menu            HowToPlay = instructions page
    // DayStart   = "Day 3 - goal 220"   Playing   = the cafe is open
    // Paused     = pause menu           DayEnd    = goal reached: shop + Next Day button
    // GameOver   = goal missed: the cafe closes
    enum class State { Title, HowToPlay, DayStart, Playing, Paused, DayEnd, GameOver };

    sf::RenderWindow window;
    sf::View view;

    Effects fx;
    Cafe cafe;
    Inventory inventory;
    PanelContext panelContext;
    CatsPanel catsPanel;
    MenuPanel menuPanel;
    CatalogPanel shopPanel;
    Panel* panels[3];  // base-class pointers for the three pop-ups

    std::vector<PantryBox> pantry;
    Fryer fryer;
    Microwave microwave;
    CoffeeMachine coffee;
    LemonadeMachine lemonade;
    Counter counter;
    Appliance* appliances[4];  // polymorphic array: fryer, microwave, coffee, lemonade
    std::unique_ptr<Food> hand;

    State state;
    State lastMusicState;   // the state the music was last set up for (so we only change the music when the state changes)
    std::string toast;
    float toastTimer;
    float clock;
    float saveTimer;
    float baristaHop;
    bool hasSave;
    bool confirmReset;
    int finishedTarget;   // the goal of the day we just finished (shown on the Day End screen)
    sf::Vector2f pointer;
    std::string wallId, floorId, outfitId;

    void updateView();
    void handleEvents();
    void leftClick(sf::Vector2f p);
    void rightClick();
    void update(float dt);
    void render();

    void showToast(const std::string& message);
    void clickAppliance(Appliance& appliance, sf::Vector2f clickPosition);
    void applyLook();
    void save() const;
    void load();
    void newGame();
    void resetKitchen();
    bool anyPanelOpen() const;
    void closePanels();
    std::string hint() const;

    // days
    void startDayScreen();        // shows the "Day N" card (the cafe is emptied and the clock reset)
    void endDay();                // time is up: goal reached -> DayEnd, goal missed -> GameOver
    bool shouldSave() const;
    void updateMusic();           // starts / pauses / stops the background music when the game state changes

    // volume controls on the pause screen (row 0 = music, row 1 = sound effects)
    sf::FloatRect volumeButton(int row, bool plus) const;
    bool clickVolume(sf::Vector2f p);
    void drawVolumeRow(int row, const std::string& label, float volume);
    bool clickPanels(sf::Vector2f p);
    std::vector<std::string> titleLabels() const;

    // layout helpers
    sf::FloatRect navRect(int i) const;
    sf::FloatRect coinRect() const;
    sf::FloatRect plusRect() const;
    sf::FloatRect pauseRect() const;
    sf::FloatRect closeShopRect() const;
    sf::FloatRect titleButton(int i) const;
    sf::FloatRect pauseButton(int i) const;
    sf::FloatRect dayButton(int i) const;
    sf::FloatRect backButton() const;
    bool overBarista(sf::Vector2f p) const;

    void drawWorld();
    void drawKitchen();
    void drawHud();
    void drawNav();
    void drawHand();
    void drawTitle();
    void drawHowToPlay();
    void drawCard(const std::string& title, sf::Color titleColor, float height);
    void drawDayStart();
    void drawDayEnd();
    void drawGameOver();
    void drawPause();

public:
    Game();
    ~Game();
    void run();
    void onMessage(const std::string& text) override;
    void onShopChanged() override;
};
