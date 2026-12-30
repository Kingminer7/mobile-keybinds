#include <Geode/Geode.hpp>
#include <Geode/modify/GameSettingsLayer.hpp>

using namespace geode::prelude;

class $modify(GameSettingsLayer) {
	static GameSettingsLayer* create(GJBaseGameLayer* p0, int p1) {
		auto ret = GameSettingsLayer::create(p0, p1);
		if (!ret) return nullptr;
		if (auto menu = ret->m_mainLayer->getChildByID("tab-menu")) {
			if (menu->getChildByID("keys-button")) return ret;
			auto button = CCMenuItemSpriteExtra::create(ButtonSprite::create("Keys",58,0,.475f,false,"goldFont.fnt","GJ_button_05.png",25.f), ret, menu_selector(GameSettingsLayer::onCustomButton));
			button->setID("keys-button");
			button->setTag(-1003);
			menu->addChild(button);
			menu->updateLayout();
		}
		return ret;
	}
};