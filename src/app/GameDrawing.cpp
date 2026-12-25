// Screens and overlays drawn by the main game.
#include "Game.hpp"
#include "Assets.hpp"
#include "Layout.hpp"
#include "Settings.hpp"
#include "UI.hpp"
#include "SoundManager.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>

// Drawing code for the game screens; input handling stays in Game.cpp.
static const char* navNames[3] = {"Our Cats", "Menu & Orders", "Shop"};
static const char* navIcons[3] = {"ui/icon_cats.png", "ui/icon_orders.png", "ui/icon_shop.png"};
void Game::render()
{
    // Day 1 is the original cafe. Day 2 and later use Halloween pictures.
    // On the Day 1 completion card, the day counter already says 2; we keep
    // the Day 1 artwork there until the player actually starts Day 2.
    bool halloween = cafe.progress.day >= 2;
    if (state == State::DayEnd && cafe.progress.day == 2) halloween = false;
// Switches between the regular and seasonal asset folders.
    Assets::setHalloween(halloween);

    window.clear(sf::Color(60, 30, 40));
    drawWorld();
    drawKitchen();
    fx.draw(window);
    drawHud();
    drawNav();
    if (state == State::Playing || state == State::Paused) drawHand();

    // day cards go under the pop-up windows, so the Shop can open on top of the Day End card
    if (state == State::DayStart) drawDayStart();
    if (state == State::DayEnd) drawDayEnd();
    if (state == State::GameOver) drawGameOver();

    for (Panel* panel : panels) panel->draw(window, pointer);
    if (state == State::Title) drawTitle();
    if (state == State::HowToPlay) drawHowToPlay();
    if (state == State::Paused) drawPause();
    window.display();
}

void Game::drawWorld()
{
    // ONE complete watercolor environment sprite per frame: awning, room,
    // furniture, kitchen, worktop and navigation footer are all precomposited.
    // 16 precomposed wall/floor variants preserve ambience upgrades without
    // stitching separate pictures together at runtime.
    const std::string scene = "env/unified_" + wallId + "_" + floorId + ".png";
    Assets::drawRect(window, scene, sf::Vector2f(0.f, 0.f), sf::Vector2f(Layout::W, Layout::H));
    cafe.drawBack(window);
    cafe.draw(window); // animated customers/cats remain independent sprites
}

// Draws the independent food and machine sprites on the counter.
void Game::drawKitchen()
{
    // Workbench is already part of the unified scene sprite.

    // A clear, hand-free wooden counter: food stations and all cooking
    // interactions remain active. The cursor-held food is not a drawn hand.

    bool binGlow = static_cast<bool>(hand);
    if (binGlow)
        UI::roundRect(window, Layout::binRect.position - sf::Vector2f(4.f, 4.f), Layout::binRect.size + sf::Vector2f(8.f, 8.f), 14.f,
                      sf::Color(255, 255, 255, static_cast<std::uint8_t>(70 + 60 * std::sin(clock * 6.f))), sf::Color::White, 2.f);
    Assets::drawFit(window, "ui/trash.png", Layout::binRect.position, Layout::binRect.size, true);

    for (const PantryBox& box : pantry) box.draw(window, UI::font(), box.contains(pointer) && !anyPanelOpen());
    for (Appliance* appliance : appliances) appliance->draw(window, UI::font());
    counter.draw(window, UI::font(), anyPanelOpen() ? sf::Vector2f(-100.f, -100.f) : pointer);

    // Intentionally no decorative player hands on top of the workstation.
}

void Game::drawHud()
{
    // Opaque status-band only; awning below is a separate, painterly scene layer.
    UI::roundRect(window, sf::Vector2f(0.f, -12.f), sf::Vector2f(Layout::W, 69.f), 16.f,
                  sf::Color(255, 236, 220), sf::Color(205, 149, 116), 1.5f);
    const Progress& p = cafe.progress;
    sf::Color fill(255, 250, 246);

    // coins
    sf::FloatRect cr = coinRect();
    UI::roundRect(window, cr, 19.f, fill, UI::ink, 2.f);
    Assets::drawFit(window, "ui/coin.png", cr.position + sf::Vector2f(4.f, 3.f), sf::Vector2f(32.f, 32.f), false);
    UI::text(window, std::to_string(p.coins), cr.position + sf::Vector2f(78.f, 5.f), 20, UI::ink, UI::Align::Center);
    UI::circle(window, plusRect().position + sf::Vector2f(16.f, 16.f), 14.f, plusRect().contains(pointer) ? sf::Color(130, 215, 100) : UI::green, UI::ink, 2.f);
    UI::textCentered(window, "+", plusRect().position + sf::Vector2f(16.f, 15.f), 22, sf::Color::White);

    // level + xp
    sf::FloatRect lr(sf::Vector2f(196.f, 8.f), sf::Vector2f(150.f, 38.f));
    UI::roundRect(window, lr, 19.f, fill, UI::ink, 2.f);
    Assets::drawFit(window, "ui/star.png", lr.position + sf::Vector2f(4.f, 3.f), sf::Vector2f(32.f, 32.f), false);
    UI::text(window, "Lv. " + std::to_string(p.level), lr.position + sf::Vector2f(42.f, 2.f), 16, UI::ink);
    UI::bar(window, lr.position + sf::Vector2f(42.f, 24.f), sf::Vector2f(94.f, 8.f), static_cast<float>(p.xp) / static_cast<float>(cafe.xpNeeded()), sf::Color(255, 190, 60), sf::Color(225, 200, 205));

    // queue
    sf::FloatRect qr(sf::Vector2f(360.f, 8.f), sf::Vector2f(130.f, 38.f));
    UI::roundRect(window, qr, 19.f, fill, UI::ink, 2.f);
    Assets::drawFit(window, "ui/people.png", qr.position + sf::Vector2f(4.f, 3.f), sf::Vector2f(32.f, 32.f), false);
    UI::text(window, "Queue: " + std::to_string(cafe.queueLength()), qr.position + sf::Vector2f(44.f, 8.f), 17, UI::ink);

    // rating
    sf::FloatRect rr(sf::Vector2f(502.f, 8.f), sf::Vector2f(212.f, 38.f));
    UI::roundRect(window, rr, 19.f, fill, UI::ink, 2.f);
    Assets::drawFit(window, "ui/smile.png", rr.position + sf::Vector2f(4.f, 3.f), sf::Vector2f(32.f, 32.f), false);
    std::string stars = std::to_string(p.rating).substr(0, 3);
    UI::text(window, "Cafe Rating:", rr.position + sf::Vector2f(44.f, 8.f), 15, UI::ink);
    Assets::drawFit(window, "ui/star.png", rr.position + sf::Vector2f(150.f, 7.f), sf::Vector2f(24.f, 24.f), false);
    UI::text(window, stars, rr.position + sf::Vector2f(176.f, 8.f), 17, UI::ink);

    // free tables
    sf::FloatRect tr(sf::Vector2f(726.f, 8.f), sf::Vector2f(140.f, 38.f));
    UI::roundRect(window, tr, 19.f, fill, UI::ink, 2.f);
    Assets::drawFit(window, "ui/icon_seating.png", tr.position + sf::Vector2f(4.f, 3.f), sf::Vector2f(32.f, 32.f), false);
    UI::text(window, "Seats: " + std::to_string(cafe.freeSeats()) + "/" + std::to_string(Layout::seatCount), tr.position + sf::Vector2f(44.f, 8.f), 16, UI::ink);

    // day number + time left
    sf::FloatRect dr(sf::Vector2f(876.f, 8.f), sf::Vector2f(160.f, 38.f));
    UI::roundRect(window, dr, 19.f, fill, UI::ink, 2.f);
    Assets::drawFit(window, "ui/stopwatch.png", dr.position + sf::Vector2f(4.f, 3.f), sf::Vector2f(32.f, 32.f), false);
    int secondsLeft = std::max(0, static_cast<int>(std::ceil(cafe.dayTimeLeft)));
    std::string timeText = std::to_string(secondsLeft / 60) + ":" + (secondsLeft % 60 < 10 ? "0" : "") + std::to_string(secondsLeft % 60);
    bool hurry = secondsLeft <= 20 && state == State::Playing;
    UI::text(window, "Day " + std::to_string(p.day) + "  " + timeText, dr.position + sf::Vector2f(44.f, 8.f), 16, hurry ? sf::Color(220, 60, 60) : UI::ink);

    // today's goal
    sf::FloatRect gr(sf::Vector2f(1046.f, 8.f), sf::Vector2f(172.f, 38.f));
    UI::roundRect(window, gr, 19.f, fill, UI::ink, 2.f);
    Assets::drawFit(window, "ui/coin.png", gr.position + sf::Vector2f(4.f, 3.f), sf::Vector2f(32.f, 32.f), false);
    bool reached = cafe.targetReached();
    UI::text(window, reached ? "Goal reached!" : "Goal: " + std::to_string(cafe.earnedToday) + "/" + std::to_string(cafe.dayTarget()),
             gr.position + sf::Vector2f(42.f, 2.f), 14, reached ? sf::Color(60, 150, 50) : UI::ink);
    float goalFraction = static_cast<float>(cafe.earnedToday) / static_cast<float>(cafe.dayTarget());
    UI::bar(window, gr.position + sf::Vector2f(42.f, 24.f), sf::Vector2f(118.f, 8.f), std::min(1.f, goalFraction), reached ? UI::green : sf::Color(255, 190, 60), sf::Color(225, 200, 205));

    // pause
    sf::FloatRect pr = pauseRect();
    UI::circle(window, pr.position + pr.size / 2.f, 21.f, pr.contains(pointer) ? sf::Color(255, 255, 255) : fill, UI::ink, 2.f);
    Assets::drawFit(window, "ui/gear.png", pr.position + sf::Vector2f(5.f, 5.f), sf::Vector2f(32.f, 32.f), false);

    // Paint over the artwork's example banner so every daily message is genuine.
    UI::roundRect(window, sf::Vector2f(393.f, 56.f), sf::Vector2f(489.f, 51.f), 24.f,
                  sf::Color(255, 246, 229), sf::Color(175, 104, 77), 2.f);
    std::string banner;
    if (state == State::Playing)
        banner = toastTimer > 0.f ? toast : hint();
    else
        banner = "Day " + std::to_string(p.day) + ": earn " + std::to_string(cafe.dayTarget()) + " coins before time runs out!";
    unsigned bannerSize = 14;
    while (UI::textWidth(banner, bannerSize) > 465.f && banner.size() > 4)
        banner.pop_back();
    UI::textCentered(window, banner, sf::Vector2f(637.f, 80.f), bannerSize, UI::ink);

    // Close Shop / Open Shop toggle button
    if (state == State::Playing)
    {
        sf::FloatRect csr = closeShopRect();
        bool closed = cafe.isShopClosed();
        UI::button(window, csr, closed ? "Open Shop" : "Close Shop", closed ? UI::Btn::Green : UI::Btn::Red,
                   csr.contains(pointer) && !anyPanelOpen(), true, 14);
    }
}

void Game::drawNav()
{
    // A single Menu & Orders button opens the same panel's two internal tabs.
    int waiting = 0;
    for (const Customer& c : cafe.allCustomers())
        if (c.state == CState::InQueue) waiting++;
    for (int i = 0; i < 3; ++i)
    {
        sf::FloatRect r = navRect(i);
        bool active = (i == 0 && catsPanel.isOpen()) || (i == 1 && menuPanel.isOpen()) ||
                      (i == 2 && shopPanel.isOpen());
        UI::button(window, r, navNames[i], active ? UI::Btn::Gold : UI::Btn::White,
                   r.contains(pointer) && !anyPanelOpen(), true, 16, navIcons[i]);
        if (i == 1 && waiting > 0)
        {
            sf::Vector2f c = r.position + sf::Vector2f(r.size.x - 8.f, 6.f);
            UI::circle(window, c, 12.f, sf::Color(240, 84, 84), UI::ink, 2.f);
            UI::textCentered(window, std::to_string(waiting), c + sf::Vector2f(0.f, -1.f), 14, sf::Color::White);
        }
    }
}

void Game::drawHand()
{
    if (!hand || anyPanelOpen()) return;
    hand->draw(window, pointer + sf::Vector2f(0.f, -6.f), 1.2f);
    UI::pill(window, hand->status(), pointer + sf::Vector2f(0.f, 44.f), 13, sf::Color(255, 250, 246, 235), UI::ink);
}

void Game::drawTitle()
{
    UI::dim(window, 170);
    sf::Vector2f c(Layout::W / 2.f, 300.f);
    UI::roundRect(window, sf::Vector2f(c.x - 340.f, 110.f), sf::Vector2f(680.f, 520.f), 30.f, sf::Color(255, 240, 245), UI::ink, 4.f);
    Assets::drawAnchor(window, "cats/cat_biscuit_sit.png", sf::Vector2f(c.x - 150.f, 218.f), 96.f);
    Assets::drawAnchor(window, "cats/cat_mochi_sit.png", sf::Vector2f(c.x + 150.f, 218.f), 96.f, 0.5f, 1.f, true);
    Assets::drawAnchor(window, "cats/cat_luna_sit.png", sf::Vector2f(c.x, 228.f), 110.f);

    // the game name
    UI::textCentered(window, "Meow and Mingle", sf::Vector2f(c.x, 262.f), 56, sf::Color(255, 140, 175), true, UI::ink, 4.f);
    UI::textCentered(window, "CAFE", sf::Vector2f(c.x, 312.f), 38, sf::Color(255, 205, 70), true, UI::ink, 3.f);
    UI::textCentered(window, "Serve burgers, coffee, cookies & lemonade - and let the cats help!", sf::Vector2f(c.x, 352.f), 15, UI::brown, false);

    // buttons (the list changes depending on whether there is a saved game)
    std::vector<std::string> labels = titleLabels();
    for (std::size_t i = 0; i < labels.size(); ++i)
    {
        sf::FloatRect r = titleButton(static_cast<int>(i));
        UI::Btn style = UI::Btn::Pink;
        if (i == 0) style = UI::Btn::Green;
        else if (labels[i] == "Quit") style = UI::Btn::Brown;
        UI::button(window, r, labels[i], style, r.contains(pointer), true, i == 0 ? 24 : 20);
    }
}

void Game::drawHowToPlay()
{
    UI::dim(window, 190);
    float cx = Layout::W / 2.f;
    UI::roundRect(window, sf::Vector2f(cx - 340.f, 110.f), sf::Vector2f(680.f, 520.f), 30.f, sf::Color(255, 240, 245), UI::ink, 4.f);
    UI::textCentered(window, "How to Play", sf::Vector2f(cx, 160.f), 40, sf::Color(255, 140, 175), true, UI::ink, 3.f);

    const char* lines[] = {"1. Click a customer at the counter to take their order",
                           "2. Pick ingredients from the pantry and cook them in the machines",
                           "3. Click the customer at the table to serve what they ordered",
                           "4. Every day has a coin GOAL and a time limit",
                           "5. Reach the goal to unlock the next day (and visit the Shop)",
                           "6. Miss the goal and your cafe closes - game over!",
                           "7. Cats make customers more patient - keep them happy",
                           "Each new day: a bigger goal, faster and less patient customers"};
    for (int i = 0; i < 8; ++i)
        UI::textCentered(window, lines[i], sf::Vector2f(cx, 214.f + 36.f * static_cast<float>(i)), 16, i == 7 ? UI::pinkDark : UI::ink, i == 7);
    UI::textCentered(window, "Right-click drops what you hold  |  Esc pauses  |  1-3 open the menus", sf::Vector2f(cx, 522.f), 13, UI::brown, false);
    UI::button(window, backButton(), "Back", UI::Btn::Green, backButton().contains(pointer), true, 22);
}

// A big pop-up card used by the Day Start, Day End and Game Over screens.
void Game::drawCard(const std::string& title, sf::Color titleColor, float height)
{
    UI::dim(window, 170);
    UI::roundRect(window, sf::Vector2f(Layout::W / 2.f - 230.f, 130.f), sf::Vector2f(460.f, height), 28.f, sf::Color(255, 240, 245), UI::ink, 4.f);
    UI::textCentered(window, title, sf::Vector2f(Layout::W / 2.f, 185.f), 38, titleColor, true, UI::ink, 3.f);
}

void Game::drawDayStart()
{
    float cx = Layout::W / 2.f;
    int minutes = static_cast<int>(cafe.dayLength()) / 60;
    int seconds = static_cast<int>(cafe.dayLength()) % 60;
    // Only the title is seasonal. The time limit, goal and scoring are unchanged.
    std::string title = "Day " + std::to_string(cafe.progress.day);
    if (cafe.progress.day >= 2) title += " - Halloween!";
    drawCard(title, sf::Color(255, 140, 175), 360.f);
    UI::textCentered(window, "Today's goal", sf::Vector2f(cx, 250.f), 17, UI::brown, false);
    UI::textCentered(window, std::to_string(cafe.dayTarget()) + " coins", sf::Vector2f(cx, 290.f), 34, UI::ink);
    UI::textCentered(window, "You have " + std::to_string(minutes) + ":" + (seconds < 10 ? "0" : "") + std::to_string(seconds) + " to earn it", sf::Vector2f(cx, 337.f), 16, UI::brown, false);
    if (cafe.progress.day > 1)
        UI::textCentered(window, "Customers arrive faster and are less patient!", sf::Vector2f(cx, 372.f), 15, UI::pinkDark);
    else
        UI::textCentered(window, "Miss the goal and the cafe closes!", sf::Vector2f(cx, 372.f), 15, UI::pinkDark);
    UI::button(window, dayButton(0), "Start Day", UI::Btn::Green, dayButton(0).contains(pointer), true, 22);
}

void Game::drawDayEnd()
{
    float cx = Layout::W / 2.f;
    drawCard("Day " + std::to_string(cafe.progress.day - 1) + " Complete!", sf::Color(120, 210, 90), 440.f);
    UI::textCentered(window, "You earned", sf::Vector2f(cx, 250.f), 17, UI::brown, false);
    UI::textCentered(window, std::to_string(cafe.earnedToday) + " / " + std::to_string(finishedTarget) + " coins", sf::Vector2f(cx, 290.f), 32, UI::ink);
    UI::textCentered(window, "Total coins: " + std::to_string(cafe.progress.coins), sf::Vector2f(cx, 336.f), 17, UI::ink, false);
    UI::textCentered(window, "Tomorrow's goal: " + std::to_string(cafe.dayTarget()) + " coins", sf::Vector2f(cx, 368.f), 17, UI::pinkDark);
    UI::button(window, dayButton(0), "Visit Shop", UI::Btn::Pink, dayButton(0).contains(pointer) && !anyPanelOpen(), true, 20, "ui/icon_shop.png");
    UI::button(window, dayButton(1), "Next Day", UI::Btn::Green, dayButton(1).contains(pointer) && !anyPanelOpen(), true, 22);
}

void Game::drawGameOver()
{
    float cx = Layout::W / 2.f;
    drawCard("Cafe Closed!", sf::Color(240, 84, 84), 440.f);
    UI::textCentered(window, "You missed today's goal", sf::Vector2f(cx, 250.f), 17, UI::brown, false);
    UI::textCentered(window, std::to_string(cafe.earnedToday) + " / " + std::to_string(cafe.dayTarget()) + " coins", sf::Vector2f(cx, 290.f), 32, UI::ink);
    UI::textCentered(window, "Days completed: " + std::to_string(cafe.progress.day - 1), sf::Vector2f(cx, 336.f), 17, UI::ink, false);
    UI::textCentered(window, "The cats will miss you...", sf::Vector2f(cx, 368.f), 17, UI::pinkDark);
    UI::button(window, dayButton(0), "Try Again", UI::Btn::Green, dayButton(0).contains(pointer), true, 22);
    UI::button(window, dayButton(1), "Main Menu", UI::Btn::Brown, dayButton(1).contains(pointer), true, 20);
}

void Game::drawPause()
{
    UI::dim(window, 170);
    UI::roundRect(window, sf::Vector2f(Layout::W / 2.f - 200.f, 170.f), sf::Vector2f(400.f, 408.f), 28.f, sf::Color(255, 240, 245), UI::ink, 4.f);
    UI::textCentered(window, "Paused", sf::Vector2f(Layout::W / 2.f, 210.f), 36, sf::Color(255, 140, 175), true, UI::ink, 3.f);
    UI::button(window, pauseButton(0), "Resume", UI::Btn::Green, pauseButton(0).contains(pointer), true, 20);
    UI::button(window, pauseButton(1), confirmReset ? "Click again to confirm!" : "New Game", confirmReset ? UI::Btn::Red : UI::Btn::Pink, pauseButton(1).contains(pointer), true, 18);
    UI::button(window, pauseButton(2), "Save & Quit", UI::Btn::Brown, pauseButton(2).contains(pointer), true, 20);
    drawVolumeRow(0, "Music", SoundManager::instance().getMusicVolume());
    drawVolumeRow(1, "Sounds", SoundManager::instance().getEffectsVolume());
    UI::textCentered(window, "Progress is saved automatically", sf::Vector2f(Layout::W / 2.f, 560.f), 13, UI::brown, false);
}

// One line on the pause screen:   Music     [-]  25%  [+]
void Game::drawVolumeRow(int row, const std::string& label, float volume)
{
    sf::FloatRect minus = volumeButton(row, false);
    sf::FloatRect plus = volumeButton(row, true);
    float middleY = minus.position.y + minus.size.y / 2.f;
    UI::text(window, label, sf::Vector2f(Layout::W / 2.f - 150.f, middleY - 11.f), 18, UI::ink);
    UI::button(window, minus, "-", UI::Btn::Pink, minus.contains(pointer), true, 22);
    UI::textCentered(window, std::to_string(static_cast<int>(volume + 0.5f)) + "%", sf::Vector2f(Layout::W / 2.f + 78.f, middleY), 17, UI::ink);
    UI::button(window, plus, "+", UI::Btn::Green, plus.contains(pointer), true, 22);
}
