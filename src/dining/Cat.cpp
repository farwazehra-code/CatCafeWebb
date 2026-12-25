// Cat positions, movement and visitor interactions.
#include "Cat.hpp"
#include <cmath>
#include <cstdlib>

const std::vector<CatBreed>& CatCatalog::breeds()
{
    static const std::vector<CatBreed> breeds = {
        {"biscuit", "Biscuit", "A playful orange tabby", 1.2f},
        {"luna", "Luna", "A kind and gentle grey tabby", 1.35f},
        {"mochi", "Mochi", "A fluffy white cuddle-monster", 1.5f},
        {"shadow", "Shadow", "A calm and mysterious night cat", 1.75f},
        {"cleo", "Cleo", "A royal Siamese - customers adore her", 2.0f},
    };
    return breeds;
}

bool Cat::isFree() const
{
    return customer < 0 && (state == CatState::Resting || state == CatState::Wandering);
}

bool Cat::isMoving() const
{
    return state == CatState::Wandering || state == CatState::ToSeat;
}

void Cat::setTarget(sf::Vector2f t)
{
    target = t;
}

sf::Vector2f Cat::randomRestSpot()
{
    // Roam along the front floor aisle in front of the tables (y = 326..330)
    static const sf::Vector2f spots[] = {{190.f, 326.f}, {310.f, 328.f}, {450.f, 326.f}, {520.f, 328.f},
                                         {640.f, 330.f}, {870.f, 330.f}, {1080.f, 330.f}, {1218.f, 328.f}};
    const int n = static_cast<int>(sizeof(spots) / sizeof(spots[0]));
    sf::Vector2f s = spots[std::rand() % n];
    s.x += static_cast<float>(std::rand() % 21 - 10);
    return s;
}

void Cat::release()
{
    customer = -1;
    seat = -1;
    state = CatState::Wandering;
    setTarget(randomRestSpot());
}

// Advances the state by the time elapsed since the previous frame.
void Cat::update(float dt)
{
    clock += dt;
    arrived = false;
    if (state == CatState::Seated) return;

    if (state == CatState::Resting)
    {
        wait -= dt;
        if (wait <= 0.f)
        {
            state = CatState::Wandering;
            setTarget(randomRestSpot());
        }
        return;
    }

    float speed = state == CatState::ToSeat ? 190.f : 80.f;
    sf::Vector2f d = target - pos;
    float len = std::sqrt(d.x * d.x + d.y * d.y);
    if (len <= speed * dt || len < 1.f)
    {
        pos = target;
        if (state == CatState::ToSeat)
        {
            state = CatState::Seated;
            arrived = true;
        }
        else
        {
            state = CatState::Resting;
            wait = 5.f + static_cast<float>(std::rand() % 90) / 10.f;
        }
        return;
    }
    pos += d / len * speed * dt;
    if (std::abs(d.x) > 2.f) faceLeft = d.x < 0.f;
}
