// Entry point that creates and runs one Game object.
#include <SFML/System/Err.hpp>
#include <cstdlib>
#include <ctime>
#include "Game.hpp"

int main()
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    std::streambuf* prevErr = sf::err().rdbuf(nullptr);
    Game game;
    sf::err().rdbuf(prevErr);
    game.run();
    return 0;
}
