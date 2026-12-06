#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/SimplePlayer.hpp>
#include <unordered_map>

using namespace geode::prelude;

static const std::unordered_map<int, int> CUBE_SWAPS = {
	{5, 433}, // over the clouds
	{6, 427}, // into the zone
	{7, 237}, // ghost ship
	{8, 269}, // bitsplotion
	{9, 287}, // skittles
	{10, 374}, // hydra
	{11, 387}, // cloud buster
	{12, 351}, // level up
	{14, 270}, // prism
	{15, 282}, // peer gynt
	{16, 265}, // ghost retention
	{17, 340}, // anaconda
};

static int remapCube(int frame) {
	auto it = CUBE_SWAPS.find(frame);
	return it != CUBE_SWAPS.end() ? it->second : frame;
}

class $modify(PlayerObject) {
	bool init(int player, int ship, GJBaseGameLayer* gameLayer, cocos2d::CCLayer* layer, bool playLayer) {
		return PlayerObject::init(remapCube(player), ship, gameLayer, layer, playLayer);
	}

	void updatePlayerFrame(int frame) {
		PlayerObject::updatePlayerFrame(remapCube(frame));
	}
};

class $modify(SimplePlayer) {
	void updatePlayerFrame(int frame, IconType type) {
		if (type == IconType::Cube)
			frame = remapCube(frame);

		SimplePlayer::updatePlayerFrame(frame, type);
	}
};