#include <Geode/Geode.hpp>
#include <Geode/modify/PlatformToolbox.hpp>
#include <Geode/utils/AndroidEvent.hpp>
#include <jni.h>

static bool g_controllerConnected;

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
		return g_controllerConnected;
	}
};

bool controllersConnected() {
    cocos2d::JniMethodInfo info;

    if (!cocos2d::JniHelper::getStaticMethodInfo(info, "com/geode/launcher/utils/GeodeUtils", "controllersConnected", "()I")) {
        return false;
    }

    jint connected = info.env->CallStaticBooleanMethod(info.classID, info.methodID);

    info.env->DeleteLocalRef(info.classID);
    return connected > 0;
}

$execute {
	geode::AndroidInputDeviceEvent().listen([](auto id, auto status){
		if (status == geode::AndroidInputDeviceStatus::Added || status == geode::AndroidInputDeviceStatus::Removed) {
			g_controllerConnected = controllersConnected();
		}
	}).leak();

	g_controllerConnected = controllersConnected();
}