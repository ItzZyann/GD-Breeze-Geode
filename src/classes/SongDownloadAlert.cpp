#include "SongDownloadAlert.hpp"

SongDownloadAlert* SongDownloadAlert::create(std::vector<int> pSongs) {
    auto ret = new SongDownloadAlert();

    if (ret && ret->init(pSongs)) {
        ret->autorelease();
        return ret;
    }

    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool SongDownloadAlert::init(std::vector<int> pSongs) {
    if (!geode::Popup::init(340.0f, 180.0f))
        return false;

    auto dir = CCDirector::get();
    auto winSize = dir->getWinSize();

    m_noElasticity = true;
    m_pendingSongs = pSongs;

    this->setTitle("Downloading Songs");

    m_progressLabel = CCLabelBMFont::create("", "bigFont.fnt");
    m_progressLabel->setScale(0.4f);
    m_progressLabel->setPosition(ccp(
        (340.0f / 2.0f),
        (180.0f / 2.0f) - 65.0f
    ));
    m_mainLayer->addChild(m_progressLabel);

    MusicDownloadManager::sharedState()
        ->addMusicDownloadDelegate(this);
    m_delegateRegistered = true;

    downloadNext();

    m_mainLayer->setPositionY(winSize.height);
    m_mainLayer->runAction(
        CCEaseElasticOut::create(
            CCMoveTo::create(0.5f,
                CCPoint(
                    winSize.width / 2.0f,
                    winSize.height / 2.0f
                )), 1.0f
        )
    );

    return true;
}

void SongDownloadAlert::safeAddDelegate() {
    if (!m_delegateRegistered) {
        MusicDownloadManager::sharedState()->addMusicDownloadDelegate(this);
        m_delegateRegistered = true;
    }
}

void SongDownloadAlert::safeRemoveDelegate() {
    if (m_delegateRegistered) {
        MusicDownloadManager::sharedState()->removeMusicDownloadDelegate(this);
        m_delegateRegistered = false;
    }
}

void SongDownloadAlert::downloadNext() {
    if (m_downloadIndex >= (int)m_pendingSongs.size()) {
        onAllDone();
        return;
    }

    int nSongID = m_pendingSongs[m_downloadIndex];

    auto sFrac = fmt::format("{} / {}", m_downloadIndex + 1, (int)m_pendingSongs.size());
    m_progressLabel->setString(sFrac.c_str());

    if (m_songWidget) {
        m_songWidget->removeFromParentAndCleanup(true);
        m_songWidget = nullptr;
    }

    auto pSongObject = SongInfoObject::create(nSongID);
    m_songWidget = CustomSongWidget::create(pSongObject, nullptr, false, false, true, false, false, false, 0, false, false);
    m_songWidget->setPosition(ccp(
        (340.0f / 2.0f),
        (180.0f / 2.0f)
    ));
    m_songWidget->onDownload(nullptr);
    m_songWidget->updateSongInfo();
    m_songWidget->getSongInfoIfUnloaded();
    m_mainLayer->addChild(m_songWidget);

    safeAddDelegate();

    auto music = MusicDownloadManager::sharedState();
    if (!music->getSongInfoObject(nSongID)) {
        // downloadSong() crashes if the manager has no info for this song yet,
        // so fetch the info first and start the download in loadSongInfoFinished.
        m_waitingForInfo = true;
        music->getSongInfo(nSongID, true);
        return;
    }

    m_waitingForInfo = false;
    music->downloadSong(nSongID);
}

void SongDownloadAlert::loadSongInfoFinished(SongInfoObject* pObject) {
    if (!m_waitingForInfo || !pObject) return;
    if (m_downloadIndex >= (int)m_pendingSongs.size()) return;
    if (pObject->m_songID != m_pendingSongs[m_downloadIndex]) return;

    m_waitingForInfo = false;
    MusicDownloadManager::sharedState()->downloadSong(pObject->m_songID);
}

void SongDownloadAlert::loadSongInfoFailed(int nId, GJSongError eErrorType) {
    if (!m_waitingForInfo) return;
    if (m_downloadIndex >= (int)m_pendingSongs.size() || m_pendingSongs[m_downloadIndex] != nId) return;

    m_waitingForInfo = false;
    m_downloadIndex++;
    this->scheduleOnce(schedule_selector(SongDownloadAlert::continueAfterFail), 1.5f);
}

void SongDownloadAlert::downloadSongFinished(int nId) {
    if (m_downloadIndex < (int)m_pendingSongs.size() && m_pendingSongs[m_downloadIndex] == nId) {
        m_downloadIndex++;
        downloadNext();
    }
}

void SongDownloadAlert::downloadSongFailed(int nId, GJSongError eErrorType) {
    if (m_downloadIndex < (int)m_pendingSongs.size() && m_pendingSongs[m_downloadIndex] == nId) {
        m_downloadIndex++;
        this->scheduleOnce(schedule_selector(SongDownloadAlert::continueAfterFail), 1.5f);
    }
}

void SongDownloadAlert::continueAfterFail(float) {
    downloadNext();
}

void SongDownloadAlert::onAllDone() {
    this->retain();

    safeRemoveDelegate();

    auto music = MusicDownloadManager::sharedState();
    std::vector<int> stillMissing;
    for (int id : m_pendingSongs) {
        if (!std::filesystem::exists(std::filesystem::path(music->pathForSong(id).c_str())))
            stillMissing.push_back(id);
    }

    if (!stillMissing.empty()) {
        m_pendingSongs = stillMissing;
        m_downloadIndex = 0;

        this->release();
        downloadNext();

        return;
    }

    FLAlertLayer::create(
        "Done!",
        "All songs downloaded!\nYou're good to go.",
        "OK")->show();

    this->removeFromParentAndCleanup(true);
    this->release();
}