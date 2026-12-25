// Shared texture loading and Day 2 Halloween image selection.
#include "Assets.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <map>
#include <memory>

// There is one shared texture cache for the whole game (Singleton).
Assets& Assets::instance()
{
    static Assets sharedAssets;
    return sharedAssets;
}

bool Assets::fileExists(const std::string& file)
{
    std::ifstream input(file, std::ios::binary);
    return input.good();
}

// Switches between the regular and seasonal asset folders.
void Assets::setHalloween(bool enabled)
{
    instance().halloweenEnabled = enabled;
}

bool Assets::isHalloween()
{
    return instance().halloweenEnabled;
}

std::string Assets::path(const std::string& relative)
{
    const char* roots[] = {"assets/", "../assets/", "../../assets/", "../../../assets/", "./"};
    if (instance().foundRoot >= 0) return std::string(roots[instance().foundRoot]) + relative;
    for (int i = 0; i < 4; ++i)
    {
        if (fileExists(std::string(roots[i]) + relative))
        {
            instance().foundRoot = i;
            return std::string(roots[i]) + relative;
        }
    }
    return std::string("assets/") + relative;
}

// Returns a cached texture, loading it only the first time.
const sf::Texture* Assets::get(const std::string& path)
{
    // Look for a Halloween drawing only when Day 2 (or later) is active.
    // No class, object, cooking timer or mouse position is changed.
    std::string selected = path;
    if (instance().halloweenEnabled)
    {
        // All five picture folders have matching Halloween PNG files.
        const std::string folders[] = {"chars/", "sprites/", "cats/", "env/", "ui/"};
        for (const std::string& folder : folders)
        {
            if (path.find(folder) == 0)
            {
                selected = "halloween/" + path;
                break;
            }
        }
    }

    // Save the two themes under DIFFERENT keys: switching days cannot reuse
    // yesterday's cached texture by accident.
    auto& store = instance().textures;
    auto found = store.find(selected);
    if (found != store.end()) return found->second.get();

    auto texture = std::make_unique<sf::Texture>();
    if (!texture->loadFromFile(Assets::path(selected)))
    {
        store[selected] = nullptr;
        return nullptr;
    }
    (void)texture->generateMipmap();
    texture->setSmooth(true);
    const sf::Texture* raw = texture.get();
    store[selected] = std::move(texture);
    return raw;
}

sf::Vector2f Assets::size(const std::string& path)
{
    const sf::Texture* texture = get(path);
    if (!texture) return sf::Vector2f(0.f, 0.f);
    sf::Vector2u s = texture->getSize();
    return sf::Vector2f(static_cast<float>(s.x), static_cast<float>(s.y));
}

bool Assets::drawRect(sf::RenderTarget& target, const std::string& path, sf::Vector2f pos, sf::Vector2f size)
{
    const sf::Texture* texture = get(path);
    if (!texture) return false;
    sf::Vector2u ts = texture->getSize();
    sf::Sprite sprite(*texture);
    sprite.setPosition(sf::Vector2f(std::round(pos.x), std::round(pos.y)));
    sprite.setScale(sf::Vector2f(size.x / static_cast<float>(ts.x), size.y / static_cast<float>(ts.y)));
    target.draw(sprite);
    return true;
}

bool Assets::drawFit(sf::RenderTarget& target, const std::string& path, sf::Vector2f pos, sf::Vector2f size, bool anchorBottom)
{
    const sf::Texture* texture = get(path);
    if (!texture) return false;
    sf::Vector2u ts = texture->getSize();
    float k = std::min(size.x / static_cast<float>(ts.x), size.y / static_cast<float>(ts.y));
    float w = static_cast<float>(ts.x) * k;
    float h = static_cast<float>(ts.y) * k;
    float x = pos.x + (size.x - w) / 2.f;
    float y = anchorBottom ? pos.y + size.y - h : pos.y + (size.y - h) / 2.f;
    sf::Sprite sprite(*texture);
    sprite.setPosition(sf::Vector2f(std::round(x), std::round(y)));
    sprite.setScale(sf::Vector2f(k, k));
    target.draw(sprite);
    return true;
}

bool Assets::drawCentered(sf::RenderTarget& target, const std::string& path, sf::Vector2f center, float width)
{
    const sf::Texture* texture = get(path);
    if (!texture) return false;
    sf::Vector2u ts = texture->getSize();
    float k = width / static_cast<float>(ts.x);
    sf::Sprite sprite(*texture);
    sprite.setOrigin(sf::Vector2f(static_cast<float>(ts.x) / 2.f, static_cast<float>(ts.y) / 2.f));
    sprite.setScale(sf::Vector2f(k, k));
    sprite.setPosition(sf::Vector2f(std::round(center.x), std::round(center.y)));
    target.draw(sprite);
    return true;
}

bool Assets::drawAnchor(sf::RenderTarget& target, const std::string& path, sf::Vector2f pos, float width,
                        float ax, float ay, bool flipX, sf::Color tint, float squashY)
{
    const sf::Texture* texture = get(path);
    if (!texture) return false;
    sf::Vector2u ts = texture->getSize();
    float k = width / static_cast<float>(ts.x);
    sf::Sprite sprite(*texture);
    sprite.setOrigin(sf::Vector2f(static_cast<float>(ts.x) * ax, static_cast<float>(ts.y) * ay));
    sprite.setScale(sf::Vector2f(flipX ? -k : k, k * squashY));
    sprite.setColor(tint);
    sprite.setPosition(sf::Vector2f(std::round(pos.x), std::round(pos.y)));
    target.draw(sprite);
    return true;
}

bool Assets::drawCrop(sf::RenderTarget& target, const std::string& path, sf::IntRect source, sf::Vector2f pos, sf::Vector2f size)
{
    const sf::Texture* texture = get(path);
    if (!texture) return false;
    sf::Sprite sprite(*texture);
    sprite.setTextureRect(source);
    sprite.setPosition(sf::Vector2f(std::round(pos.x), std::round(pos.y)));
    sprite.setScale(sf::Vector2f(size.x / static_cast<float>(source.size.x), size.y / static_cast<float>(source.size.y)));
    target.draw(sprite);
    return true;
}

void Assets::clear()
{
    instance().textures.clear();
}
