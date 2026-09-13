#include <Geode/modify/MenuLayer.hpp>
#include "Settings.hpp"
#include "Utils.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
	Manager::getSharedInstance()->accountID = GJAccountManager::get()->m_accountID;
	(void) Mod::get()->registerCustomSettingType("configdir", &MyButtonSettingV3::parse);
	(void) Mod::get()->registerCustomSettingType("updatelists", &MyButtonSettingV3::parse);
	(void) Utils::updateLists();
	Mod::get()->setLoggingEnabled(Utils::getBool("logging"));
	listenForSettingChanges<bool>("logging", [](const bool logging){
		Mod::get()->setLoggingEnabled(logging);
	});
}

$on_game(Loaded) {
	Manager* manager = Manager::getSharedInstance();
	GameManager* gm = GameManager::get();
	manager->userID = gm->m_playerUserID.value();
	manager->username = geode::utils::string::toLower(gm->m_playerName);
}
