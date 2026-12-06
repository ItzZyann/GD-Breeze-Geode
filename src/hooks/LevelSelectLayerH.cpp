#include "LevelSelectLayerH.hpp"
#include "../classes/RequiredSongs.hpp"

// credits to iArtie
// for FreeGames mod
bool LevelSelectLayerH::init(int pPage) {
    if (pPage >= 6000) pPage -= 6000;
    pPage = std::clamp(pPage, 0, 12);

    if (!LevelSelectLayer::init(pPage)) return false;

    m_scrollLayer->m_dynamicObjects->removeAllObjects();

    auto dotsArray = CCArrayExt<CCSprite*>(m_scrollLayer->m_dots);
    for (CCSprite* dot : dotsArray) {
        dot->removeFromParent();
    }
    m_scrollLayer->m_dots->removeAllObjects();

    for (int i = 6001; i <= 6012; i++) {
        m_scrollLayer->m_dynamicObjects->addObject(GameLevelManager::get()->getMainLevel(i, true));
    }

    auto comingSoon = GJGameLevel::create();
    comingSoon->m_levelID = -1;
    m_scrollLayer->m_dynamicObjects->addObject(comingSoon);

    auto batchNode = CCSpriteBatchNode::create("smallDot.png", 29);
    m_scrollLayer->addChild(batchNode, 5);

    for (int i = 0; i < m_scrollLayer->m_dynamicObjects->count(); i++) {
        auto sprite = CCSprite::create("smallDot.png");
        batchNode->addChild(sprite);
        m_scrollLayer->m_dots->addObject(sprite);
    }

    m_scrollLayer->updateDots(0.f);
    m_scrollLayer->updatePages();

    this->updatePageWithObject(
        m_scrollLayer->m_pages->objectAtIndex(pPage % 3),
        m_scrollLayer->m_dynamicObjects->objectAtIndex(pPage)
    );

    this->m_scrollLayer->repositionPagesLooped();

    return true;
}

void LevelSelectLayerH::onDownload(CCObject* pSender) {
    std::vector<int> songs(std::begin(REQUIRED_SONGS), std::end(REQUIRED_SONGS));
    std::vector<int> sfx;

    auto popup = AudioAssetsBrowser::create(songs, sfx);

    auto layer = popup->m_mainLayer;
    auto menu = popup->m_buttonMenu;

    auto title = (CCLabelBMFont*)(layer->getChildren()->objectAtIndex(1));
    title->setString("Level Soundtracks");

    auto infoBtn = (InfoAlertButton*)(menu->getChildren()->objectAtIndex(1));
    infoBtn->removeFromParent();

    popup->show();
}

#ifndef GEODE_IS_IOS
ccColor3B LevelSelectLayerH::colorForPage(int pPageID) {
    int count = m_scrollLayer->m_dynamicObjects->count();
    int page = (count + (pPageID % count)) % count;

    auto GM = GameManager::get();
    int colIDs[12] = { 5, 7, 8, 9, 10, 11, 1, 3, 4, 5, 94, 8 };

    return GM->colorForIdx(colIDs[page % 12]);
}
#endif