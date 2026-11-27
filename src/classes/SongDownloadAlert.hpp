#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>

using namespace geode::prelude;

class SongDownloadAlert : public geode::Popup, public MusicDownloadDelegate {
public:
    std::vector<int> m_pendingSongs;
    int m_downloadIndex = 0;
    bool m_delegateRegistered = false;
    bool m_waitingForInfo = false;
    cocos2d::CCLabelBMFont* m_progressLabel = nullptr;
    CustomSongWidget* m_songWidget = nullptr;

    static SongDownloadAlert* create(std::vector<int> pSongs);
    bool init(std::vector<int> pSongs);

    void safeAddDelegate();
    void safeRemoveDelegate();

    void downloadNext();
    void continueAfterFail(float);
    void onAllDone();

    void downloadSongStarted(int nId) override { }
    void downloadSongFinished(int nId) override;
    void downloadSongFailed(int nId, GJSongError eErrorType) override;
    void loadSongInfoFinished(SongInfoObject* pObject) override;
    void loadSongInfoFailed(int nId, GJSongError eErrorType) override;
};