#pragma once

// Game balancing values; change these and rebuild.
class Settings
{
public:
    static constexpr float firstDaySeconds = 120.f;
    static constexpr float extraSecondsPerDay = 60.f;
    static constexpr int firstDayTarget = 200;
    static constexpr int targetMultiplierPerDay = 2;
    static constexpr int maxDayTarget = 100000000;
    static constexpr float baseSpawnSeconds = 15.f;
    static constexpr float spawnFasterPerLevel = 1.1f;
    static constexpr float minBaseSpawnSeconds = 6.5f;
    static constexpr float spawnFasterPerDay = 0.08f;
    static constexpr float spawnTimeFloor = 0.40f;
    static constexpr float basePatience = 75.f;
    static constexpr float queuePatience = 40.f;
    static constexpr float lessPatientPerDay = 0.04f;
    static constexpr float patienceFloor = 0.60f;
    static constexpr int firstDayQueueLimit = 3;
    static constexpr int daysPerExtraQueueSpot = 2;
    static constexpr int maxQueueLimit = 5;
    static constexpr int daysPerExtraOrderLevel = 2;
    static constexpr float musicVolume = 25.f;
    static constexpr float effectsVolume = 80.f;
    static constexpr float quietMusicFactor = 0.5f;
    static constexpr float volumeStep = 10.f;
    static constexpr float angryLoudness = 0.80f;
    static constexpr float giggleLoudness = 0.75f;
    static constexpr float meowLoudness = 0.85f;
    static constexpr float soundCooldownSeconds = 0.20f;

    static float dayLengthFor(int day);
    static int dayTargetFor(int day);
    static int queueLimitFor(int day);
    static int orderLevelBonusFor(int day);
};
