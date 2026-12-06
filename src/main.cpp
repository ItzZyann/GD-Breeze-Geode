#include <Geode/Geode.hpp>
#include <Geode/modify/GManager.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/modify/OptionsLayer.hpp>
#include "classes/RequiredSongs.hpp"
#include "classes/IconRewards.hpp"

using namespace geode::prelude;

class $modify(GManager) {
public:
    void setup() {
        auto compare = std::string(m_fileName);
        compare.insert(std::string_view(compare).find(".dat"), "-BREEZE");

        m_fileName = compare;
        GManager::setup();
    }
};

class $modify(GameManager) {
public:
    bool isIconUnlocked(int pID, IconType pType) {
    	if (pType == IconType::Cube) {
            if (auto reward = rewardForIcon(pID)) {
            	return AchievementManager::sharedState()
                            ->isAchievementEarned(reward->achID);
            }
    	}
    
    	return true;
    }

    bool isColorUnlocked(int pID, UnlockType pType) { return true; }
};

// updated hehehe
// now with audio assets browser
class $modify(OptionsLayer) {
public:
#ifndef GEODE_IS_IOS
    void onSoundtracks(CCObject* pSender) {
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
#endif
};