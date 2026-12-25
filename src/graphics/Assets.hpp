#pragma once
#include <SFML/Graphics.hpp>
#include <string>

#include <map>
#include <memory>

class Assets
{
private:
    std::map<std::string, std::unique_ptr<sf::Texture>> textures;
    int foundRoot = -1;
    bool halloweenEnabled = false;

    Assets() = default;
    static bool fileExists(const std::string& path);

public:
    Assets(const Assets&) = delete;
    Assets& operator=(const Assets&) = delete;
    static Assets& instance();

    // Simple day theme switch: false = Day 1, true = Halloween Day 2+.
    // This ONLY changes pictures; cooking and customers work exactly as before.
    static void setHalloween(bool enabled);
    static bool isHalloween();

    // Finds a file inside the assets folder (works when started from the project root,
    // from a build/ sub-folder, or from an IDE's default working directory).
    static std::string path(const std::string& relative);

    static const sf::Texture* get(const std::string& path);
    static sf::Vector2f size(const std::string& path);   // texture size in pixels, (0,0) when missing

    static bool drawRect(sf::RenderTarget& target, const std::string& path, sf::Vector2f pos, sf::Vector2f size);
    static bool drawFit(sf::RenderTarget& target, const std::string& path, sf::Vector2f pos, sf::Vector2f size, bool anchorBottom);
    static bool drawCentered(sf::RenderTarget& target, const std::string& path, sf::Vector2f center, float width);

    // Draws the sprite with a given width; (ax, ay) is the point of the sprite (0..1) placed on `pos`.
    // Bottom-centre anchoring = (0.5, 1).  squashY lets characters "bounce" while walking.
    static bool drawAnchor(sf::RenderTarget& target, const std::string& path, sf::Vector2f pos, float width,
                    float ax = 0.5f, float ay = 1.f, bool flipX = false, sf::Color tint = sf::Color::White, float squashY = 1.f);

    // Draws only part of the sprite (source rectangle in pixels) stretched into dest.
    static bool drawCrop(sf::RenderTarget& target, const std::string& path, sf::IntRect source, sf::Vector2f pos, sf::Vector2f size);

    static void clear();
};
