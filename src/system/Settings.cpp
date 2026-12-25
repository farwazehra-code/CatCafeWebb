// Day goals, timing and difficulty calculations.
#include "Settings.hpp"

float Settings::dayLengthFor(int day)
{
    return firstDaySeconds + extraSecondsPerDay * static_cast<float>(day - 1);
}
int Settings::dayTargetFor(int day)
{
    int target = firstDayTarget;
    for (int index = 2; index <= day; index++)
    {
        if (target >= maxDayTarget / targetMultiplierPerDay) return maxDayTarget;
        target = target * targetMultiplierPerDay;
    }
    return target;
}
int Settings::queueLimitFor(int day)
{
    int limit = firstDayQueueLimit + (day - 1) / daysPerExtraQueueSpot;
    if (limit > maxQueueLimit) limit = maxQueueLimit;
    return limit;
}
int Settings::orderLevelBonusFor(int day)
{
    return (day - 1) / daysPerExtraOrderLevel;
}
