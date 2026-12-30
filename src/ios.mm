#include <Foundation/Foundation.h>
#include <Geode/Geode.hpp>
#include <Geode/modify/PlatformToolbox.hpp>
#include <GameController/GameController.h>
#include <objc/message.h>
#include <objc/runtime.h>
#include <UIKit/UIKit.h>

static int g_controllersConnected = 0;

class $modify(PlatformToolbox) {
	static void onModify(auto& self) {
		if (auto res = self.getHook("PlatformToolbox::isControllerConnected")) {
			geode::Hook* hook = res.unwrap();
			hook->setAutoEnable(geode::Mod::get()->getSettingValue<bool>("controller-ui"));
			geode::listenForSettingChanges<bool>("controller-ui", [hook](bool val){
				(void) hook->toggle(val);
			});
		} else {
			geode::log::error("Failed to get hook: {}", res.unwrapErr());
		}
	}

	static bool isControllerConnected() {
		return g_controllersConnected > 0;
	}
};

$execute {
    [[NSNotificationCenter defaultCenter] addObserverForName: GCControllerDidConnectNotification object:nil queue:nil usingBlock:^(NSNotification* note) {
		 g_controllersConnected++;
	}];

	[[NSNotificationCenter defaultCenter] addObserverForName: GCControllerDidDisconnectNotification object:nil queue:nil usingBlock:^(NSNotification* note) {
		 g_controllersConnected--;
	}];

	g_controllersConnected = [[GCController controllers] count];
}