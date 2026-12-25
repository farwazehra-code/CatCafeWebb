// Shared background music and sound effects.
#include "SoundManager.hpp"
#include "Assets.hpp"
#include "Settings.hpp"
#include <algorithm>

// SoundEffect owns a loaded buffer and its sound player.
bool SoundEffect::load(const std::string& file, float volumeScale)
{
    loudness = volumeScale;
    if (!buffer.loadFromFile(file)) return false;
    player = std::make_unique<sf::Sound>(buffer);
    return true;
}

void SoundEffect::play(float volume)
{
    if (!player) return;
    if (cooldown.getElapsedTime().asSeconds() < Settings::soundCooldownSeconds) return;
    cooldown.restart();
    player->setVolume(volume * loudness);
    player->stop();
    player->play();
}

void SoundEffect::stop()
{
    if (player) player->stop();
}

SoundManager& SoundManager::instance()
{
    static SoundManager sound;
    return sound;
}

// Load the sound files only once. Missing files leave the game silent.
void SoundManager::init()
{
    if (ready) return;
    ready = true;
    angry.load(Assets::path("sounds/angry_leave.wav"), Settings::angryLoudness);
    giggle.load(Assets::path("sounds/happy_giggle.wav"), Settings::giggleLoudness);
    for (int i = 0; i < 3; i++)
    {
        meows[i].load(Assets::path("sounds/cat_meow_" + std::to_string(i + 1) + ".wav"),
                      Settings::meowLoudness);
    }
    music = std::make_unique<sf::Music>();
    if (music->openFromFile(Assets::path("sounds/cafe_music.ogg")))
    {
        music->setLooping(true);
        applyMusicVolume();
    }
    else music.reset();
}

void SoundManager::shutdown()
{
    stopMusic();
    angry.stop();
    giggle.stop();
    for (int i = 0; i < 3; i++) meows[i].stop();
    music.reset();
    ready = false;
}

void SoundManager::playAngry() { angry.play(effectsVolume); }
void SoundManager::playGiggle() { giggle.play(effectsVolume); }
void SoundManager::playMeow()
{
    if (meowCooldown.getElapsedTime().asSeconds() < Settings::soundCooldownSeconds) return;
    meowCooldown.restart();
    meows[nextMeow].play(effectsVolume);
    nextMeow = (nextMeow + 1) % 3;
}

void SoundManager::applyMusicVolume()
{
    if (!music) return;
    if (quiet) music->setVolume(musicVolume * Settings::quietMusicFactor);
    else music->setVolume(musicVolume);
}
void SoundManager::playMusic()
{
    if (!music) return;
    applyMusicVolume();
    if (music->getStatus() != sf::SoundSource::Status::Playing) music->play();
}
void SoundManager::pauseMusic() { if (music) music->pause(); }
void SoundManager::stopMusic() { if (music) music->stop(); }
void SoundManager::setMusicQuiet(bool value) { quiet = value; applyMusicVolume(); }
void SoundManager::setMusicVolume(float value)
{
    musicVolume = std::clamp(value, 0.f, 100.f);
    applyMusicVolume();
}
float SoundManager::getMusicVolume() const { return musicVolume; }
void SoundManager::setEffectsVolume(float value)
{
    effectsVolume = std::clamp(value, 0.f, 100.f);
}
float SoundManager::getEffectsVolume() const { return effectsVolume; }
