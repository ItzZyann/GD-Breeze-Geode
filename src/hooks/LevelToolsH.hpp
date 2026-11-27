#pragma once
#include <Geode/Geode.hpp>
#include <Geode/modify/LevelTools.hpp>

class $modify(LevelToolsH, LevelTools) {
public:
    $override static GJGameLevel* getLevel(int pLevelID, bool pLoaded);
    $override static bool verifyLevelIntegrity(std::string pStr, int pID);
};