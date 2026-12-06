#include "AchievementManagerH.hpp"
#include <Geode/modify/PlayLayer.hpp>
#include "../classes/IconRewards.hpp"

#ifndef GEODE_IS_IOS
void AchievementManagerH::addManualAchievements() {
    addAchievement("breeze.ach.level01", "Over The Clouds", "Completed 'Over The Clouds' in Normal mode", "Complete 'Over The Clouds' in Normal mode", "icon_05", 1);
    addAchievement("breeze.ach.level02", "into the zone", "Completed 'into the zone' in Normal mode", "Complete 'into the zone' in Normal mode", "icon_06", 1);
    addAchievement("breeze.ach.level03", "Ghost Ship", "Completed 'Ghost Ship' in Normal mode", "Complete 'Ghost Ship' in Normal mode", "icon_07", 1);
    addAchievement("breeze.ach.level04", "Bitsplosion", "Completed 'Bitsplosion' in Normal mode", "Complete 'Bitsplosion' in Normal mode", "icon_08", 1);
    addAchievement("breeze.ach.level05", "Skittles", "Completed 'Skittles' in Normal mode", "Complete 'Skittles' in Normal mode", "icon_09", 1);
    addAchievement("breeze.ach.level06", "Hydra", "Completed 'Hydra' in Normal mode", "Complete 'Hydra' in Normal mode", "icon_10", 1);
    addAchievement("breeze.ach.level07", "Cloud Buster", "Completed 'Cloud Buster' in Normal mode", "Complete 'Cloud Buster' in Normal mode", "icon_11", 1);
    addAchievement("breeze.ach.level08", "Level Up", "Completed 'Level Up' in Normal mode", "Complete 'Level Up' in Normal mode", "icon_12", 1);
    addAchievement("breeze.ach.level09", "Prism", "Completed 'Prism' in Normal mode", "Complete 'Prism' in Normal mode", "icon_14", 1);
    addAchievement("breeze.ach.level10", "Peer Gynt", "Completed 'Peer Gynt' in Normal mode", "Complete 'Peer Gynt' in Normal mode", "icon_15", 1);
    addAchievement("breeze.ach.level11", "Ghost Retention", "Completed 'Ghost Retention' in Normal mode", "Complete 'Ghost Retention' in Normal mode", "icon_16", 1);
    addAchievement("breeze.ach.level12", "Anaconda", "Completed 'Anaconda' in Normal mode", "Complete 'Anaconda' in Normal mode", "icon_17", 1);
}

std::string AchievementManagerH::achievementForUnlock(int pID, UnlockType pType) {
    if (pType == UnlockType::Cube) {
        if (auto reward = rewardForIcon(pID))
            return reward->achID;
    }

    return AchievementManager::achievementForUnlock(pID, pType);
}
#endif

class $modify(PlayLayer) {
public:
    void levelComplete() {
        PlayLayer::levelComplete();

        if (m_isPracticeMode || m_isTestMode) return;

        auto reward = rewardForLevel(m_level->m_levelID);
        if (!reward) return;

        GameManager::sharedState()->reportAchievementWithID(reward->achID, 100, false);
    }
};