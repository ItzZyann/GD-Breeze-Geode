#pragma once
#include <Geode/Geode.hpp>
#include <Geode/modify/LevelSelectLayer.hpp>

class $modify(LevelSelectLayerH, LevelSelectLayer) {
public:
    $override bool init(int pPageID);
    $override cocos2d::ccColor3B colorForPage(int pPageID);
};