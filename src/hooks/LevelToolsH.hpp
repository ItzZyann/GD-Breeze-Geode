#pragma once
#include <Geode/Geode.hpp>
#include <Geode/modify/LevelTools.hpp>

class $modify(LevelToolsH, LevelTools) {
public:
#ifndef GEODE_IS_IOS
    // LevelTools::getLevel has no iOS address in the bindings.
    $override static GJGameLevel* getLevel(int pLevelID, bool pLoaded);
#endif
    $override static bool verifyLevelIntegrity(std::string pStr, int pID);
};