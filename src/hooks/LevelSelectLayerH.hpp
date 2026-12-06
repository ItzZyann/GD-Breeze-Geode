#pragma once
#include <Geode/Geode.hpp>
#include <Geode/modify/LevelSelectLayer.hpp>

using namespace geode::prelude;

class $modify(LevelSelectLayerH, LevelSelectLayer) {
public:
    $override bool init(int pPage);
    $override void onDownload(CCObject* pSender);
#ifndef GEODE_IS_IOS
    $override ccColor3B colorForPage(int pPageID);
#endif
};