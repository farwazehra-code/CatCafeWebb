#pragma once
#include <SFML/Audio.hpp>
#include <memory>
#include <string>

// A small object owns each sound effect, keeping playback details private.
class SoundEffect
{
private:
    sf::SoundBuffer buffer;
    std::unique_ptr<sf::Sound> player;
    sf::Clock cooldown;
    float loudness = 1.f;

public:
    bool load(const std::string& file, float volumeScale);
    void play(float volume);
    void stop();
};

// Singleton: one music player and one set of sounds for the whole game.
class SoundManager
{
private:
    SoundEffect angry;
    SoundEffect giggle;
    SoundEffect meows[3];
    std::unique_ptr<sf::Music> music;
    sf::Clock meowCooldown;
    float musicVolume = 25.f;
    float effectsVolume = 80.f;
    bool quiet = false;
    bool ready = false;
    int nextMeow = 0;

    SoundManager() = default;
    void applyMusicVolume();

public:
    SoundManager(const SoundManager&) = delete;
    SoundManager& operator=(const SoundManager&) = delete;
    static SoundManager& instance();

    void init();
    void shutdown();
    void playAngry();
    void playGiggle();
    void playMeow();
    void playMusic();
    void pauseMusic();
    void stopMusic();
    void setMusicQuiet(bool quiet);
    void setMusicVolume(float volume);
    float getMusicVolume() const;
    void setEffectsVolume(float volume);
    float getEffectsVolume() const;
};
