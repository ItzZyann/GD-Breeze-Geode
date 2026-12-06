#pragma once
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(MenuLayerH, MenuLayer) {
    struct Fields {
        CCMenu* m_bottomMenu;
        CCMenu* m_mainMenu;
        CCMenu* m_rightSideMenu;

        CCMenuItemSpriteExtra* m_achBtn;
        CCMenuItemSpriteExtra* m_creatorBtn;
        CCMenuItemSpriteExtra* m_dailyBtn;
    };

public:
    $override virtual bool init();
    $override void onPlay(CCObject* pSender);
    $override void onCreator(CCObject* pSender);

    void onCredits(CCObject* pSender);
    void onOnlyFullVersion(CCObject* pSender);
};