#pragma once
#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace SongDownloadAlert {
    std::vector<int> getMissingSongs();
    void show(const std::vector<int>& pSongs);
}
