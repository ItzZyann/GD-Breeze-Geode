#include "LevelToolsH.hpp"
#include <Geode/Enums.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/LocalLevelManager.hpp>
using namespace geode::prelude;

// Credits to capeling for
// custom level thingy
GJGameLevel* LevelToolsH::getLevel(int pLevelID, bool pLoaded) {
    auto level = GJGameLevel::create();

    switch (pLevelID) {
        case 1:
            level->m_levelName = "Over The Clouds";
            level->m_songID = 1096146;
            level->m_audioTrack = -1;
            level->m_stars = 3;
            level->m_difficulty = GJDifficulty::Normal;
            break;

        case 2:
            level->m_levelName = "into the zone";
            level->m_songID = 1100206;
            level->m_audioTrack = -1;
            level->m_stars = 5;
            level->m_difficulty = GJDifficulty::Hard;
            break;

        case 3:
            level->m_levelName = "Ghost Ship";
            level->m_songID = 1097395;
            level->m_audioTrack = -1;
            level->m_stars = 6;
            level->m_difficulty = GJDifficulty::Harder;
            break;

        case 4:
            level->m_levelName = "Bitsplosion";
            level->m_songID = 1029200;
            level->m_audioTrack = -1;
            level->m_stars = 9;
            level->m_difficulty = GJDifficulty::Insane;
            break;

        case 5:
            level->m_levelName = "Skittles";
            level->m_songID = 408406;
            level->m_audioTrack = -1;
            level->m_stars = 6;
            level->m_difficulty = GJDifficulty::Harder;
            break;

        case 6:
            level->m_levelName = "Hydra";
            level->m_songID = 725417;
            level->m_audioTrack = -1;
            level->m_stars = 8;
            level->m_difficulty = GJDifficulty::Insane;
            break;

        case 7:
            level->m_levelName = "Cloud Buster";
            level->m_songID = 1154664;
            level->m_audioTrack = -1;
            level->m_stars = 7;
            level->m_difficulty = GJDifficulty::Harder;
            break;

        case 8:
            level->m_levelName = "Level Up";
            level->m_songID = 1213514;
            level->m_audioTrack = -1;
            level->m_stars = 7;
            level->m_difficulty = GJDifficulty::Harder;
            break;

        case 9:
            level->m_levelName = "Prism";
            level->m_songID = 894861;
            level->m_audioTrack = -1;
            level->m_stars = 8;
            level->m_difficulty = GJDifficulty::Insane;
            break;

        case 10:
            level->m_levelName = "Peer Gynt";
            level->m_songID = 724710;
            level->m_audioTrack = -1;
            level->m_stars = 9;
            level->m_difficulty = GJDifficulty::Insane;
            break;

        case 11:
            level->m_levelName = "Ghost Retention";
            level->m_songID = 750153;
            level->m_audioTrack = -1;
            level->m_stars = 6;
            level->m_difficulty = GJDifficulty::Harder;
            break;

        case 12:
            level->m_levelName = "Anaconda";
            level->m_songID = 10009134;
            level->m_audioTrack = -1;
            level->m_stars = 5;
            level->m_difficulty = GJDifficulty::Hard;
            break;

        default:
            return LevelTools::getLevel(pLevelID, pLoaded);
    }

    level->m_levelID = pLevelID;
    level->m_coins = 3;
    level->m_levelType = GJLevelType::Main;
    level->m_levelString = LocalLevelManager::get()->getMainLevelString(pLevelID);

    return level;
}

bool LevelToolsH::verifyLevelIntegrity(std::string pStr, int pID) { return true; }