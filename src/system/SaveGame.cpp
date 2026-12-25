// Reading and writing a small key/value progress file.
#include "SaveGame.hpp"
#include <cstdio>
#include <fstream>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
// Browser build: keep a copy of the save file in localStorage.
EM_JS(void, webRestoreSave, (const char* name), {
    const key = UTF8ToString(name);
    try {
        const text = localStorage.getItem(key);
        if (text !== null) FS.writeFile(key, text);
    } catch (e) {}
});
EM_JS(void, webStoreSave, (const char* name), {
    const key = UTF8ToString(name);
    try {
        if (FS.analyzePath(key).exists) localStorage.setItem(key, FS.readFile(key, { encoding: 'utf8' }));
        else localStorage.removeItem(key);
    } catch (e) {}
});
#endif

bool SaveGame::exists()
{
#ifdef __EMSCRIPTEN__
    webRestoreSave(fileName);
#endif
    std::ifstream in(fileName);
    return in.good();
}

bool SaveGame::write(const std::map<std::string, std::string>& values)
{
    std::ofstream out(fileName, std::ios::trunc);
    if (!out) return false;
    for (const auto& pair : values) out << pair.first << "=" << pair.second << "\n";
    out.close();
#ifdef __EMSCRIPTEN__
    webStoreSave(fileName);
#endif
    return !out.fail();
}

std::map<std::string, std::string> SaveGame::read()
{
#ifdef __EMSCRIPTEN__
    webRestoreSave(fileName);
#endif
    std::map<std::string, std::string> values;
    std::ifstream in(fileName);
    std::string line;
    while (std::getline(in, line))
    {
        std::size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        values[line.substr(0, eq)] = line.substr(eq + 1);
    }
    return values;
}

void SaveGame::erase()
{
    std::remove(fileName);
#ifdef __EMSCRIPTEN__
    webStoreSave(fileName);
#endif
}

// Invalid or missing save entries use the given default value.
int SaveGame::number(const std::map<std::string, std::string>& values,
                     const std::string& key, int fallback)
{
    auto found = values.find(key);
    if (found == values.end()) return fallback;
    try { return std::stoi(found->second); }
    catch (...) { return fallback; }
}
