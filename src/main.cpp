#include <Geode/Geode.hpp>
#include <Geode/modify/GManager.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/modify/GameLevelManager.hpp>
#include <Geode/modify/LevelSelectLayer.hpp>
#include <Geode/modify/LocalLevelManager.hpp>
#include <Geode/modify/OptionsLayer.hpp>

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
    bool isIconUnlocked(int pID, IconType pType) { return true; }
    bool isColorUnlocked(int pID, UnlockType pType) { return true; }
};

class OSTAlertDelegate : public FLAlertLayerProtocol {
public:
    void FLAlert_Clicked(FLAlertLayer* alert, bool btn2) override {
        if (btn2) {
            CCApplication::get()
                ->openURL("https://www.youtube.com/playlist?list=PLBBonLwBVoog");
        }
    }
};

class $modify(LevelSelectLayer) {
    struct Fields {
        OSTAlertDelegate* m_delegate = nullptr;
    };

public:
    void onDownload(CCObject* pSender) {
        m_fields->m_delegate = new OSTAlertDelegate();

        auto alert = FLAlertLayer::create(
            m_fields->m_delegate,
            "Game Soundtracks",
            "Are you sure you want to go to the <cy>GD Breeze OST</c> playlist?",
            "Cancel",
            "Yes",
            300.0f
        );
        alert->show();
    }
};

class $modify(OptionsLayer) {
    struct Fields {
        OSTAlertDelegate* m_delegate = nullptr;
    };

public:
    void onSoundtracks(CCObject* pSender) {
        m_fields->m_delegate = new OSTAlertDelegate();

        auto alert = FLAlertLayer::create(
            m_fields->m_delegate,
            "Game Soundtracks",
            "Are you sure you want to go to the <cy>GD Breeze OST</c> playlist?",
            "Cancel",
            "Yes",
            300.0f
        );
        alert->show();
    }
};

class $modify(LocalLevelManager) {
    std::string getMainLevelString(int pID) {
        if (pID >= 1 && pID <= 12) {
            auto path = Mod::get()->getResourcesDir() / fmt::format("{}.txt", pID);
            auto result = utils::file::readString(path);
            
            if (result)
                return result.unwrap();
        }
        
        return LocalLevelManager::getMainLevelString(pID);
    }
};

// a simple workaround
// since main levels gets the info inside GLM :sob:
class $modify(GameLevelManager) {
    GJGameLevel* getMainLevel(int levelID, bool dontGetLevelString) {
        auto level = GameLevelManager::getMainLevel(levelID, dontGetLevelString);
        
        if (!level || levelID < 1 || levelID > 12) return level;

        auto info = LevelTools::getLevel(levelID, true);
        level->m_levelName = info->m_levelName;
        level->m_songID = info->m_songID;
        level->m_audioTrack = info->m_audioTrack;
        level->m_stars = info->m_stars.value();
        level->m_difficulty = info->m_difficulty;
        level->m_coins = info->m_coins;

        return level;
    }
};