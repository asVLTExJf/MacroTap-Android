#pragma once
#include <Geode/Geode.hpp>

class MacroTapPopup : public geode::Popup<> {
protected:
    bool setup() override;
public:
    static MacroTapPopup* create();
};

class MacroTapOverlay : public cocos2d::CCNode {
public:
    static MacroTapOverlay* create();
    bool init() override;
    void onTap(cocos2d::CCObject*);
};
