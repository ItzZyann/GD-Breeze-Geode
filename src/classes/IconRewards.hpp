#pragma once
#include <Geode/Geode.hpp>

struct IconReward {
	int levelID;
	int iconID;
	const char* achID;
	const char* name;
};

inline constexpr std::array<IconReward, 12> ICON_REWARDS = {{
	{6001, 5, "breeze.ach.level01", "Over The Clouds"},
	{6002, 6, "breeze.ach.level02", "into the zone"},
	{6003, 7, "breeze.ach.level03", "Ghost Ship"},
	{6004, 8, "breeze.ach.level04", "Bitsplosion"},
	{6005, 9, "breeze.ach.level05", "Skittles"},
	{6006, 10, "breeze.ach.level06", "Hydra"},
	{6007, 11, "breeze.ach.level07", "Cloud Buster"},
	{6008, 12, "breeze.ach.level08", "Level Up"},
	{6009, 14, "breeze.ach.level09", "Prism"},
	{6010, 15, "breeze.ach.level10", "Peer Gynt"},
	{6011, 16, "breeze.ach.level11", "Ghost Retention"},
	{6012, 17, "breeze.ach.level12", "Anaconda"},
}};

inline const IconReward* rewardForLevel(int pLevelID) {
	for (auto& r : ICON_REWARDS)
        if (r.levelID == pLevelID) return &r;
	
    return nullptr;
}

inline const IconReward* rewardForIcon(int pLevelID) {
	for (auto& r : ICON_REWARDS)
        if (r.iconID == pLevelID) return &r;
	
    return nullptr;
}