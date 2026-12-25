#pragma once
#include <map>
#include <string>

// Tiny key=value save file so progress (coins, level, shop purchases) survives restarts.
class SaveGame
{
public:
    static constexpr const char* fileName = "catcafe_save.txt";
    static bool exists();
    static bool write(const std::map<std::string, std::string>& values);
    static std::map<std::string, std::string> read();
    static void erase();
    static int number(const std::map<std::string, std::string>& values,
                      const std::string& key, int fallback);
};
