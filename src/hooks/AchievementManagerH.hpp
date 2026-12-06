#pragma once
#include <Geode/Geode.hpp>
#include <Geode/modify/AchievementManager.hpp>

using namespace geode::prelude;

class $modify(AchievementManagerH, AchievementManager) {
public:
#ifndef GEODE_IS_IOS
    $override void addManualAchievements();
    $override std::string achievementForUnlock(int pID, UnlockType pType);
#endif
};