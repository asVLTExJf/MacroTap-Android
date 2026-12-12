#include "MacroTap.hpp"
#include "XDBotBridge.hpp"
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <filesystem>
#include <vector>

using namespace geode::prelude;
namespace fs = std::filesystem;

static std::string macroDirectory() {
    auto configured = Mod::get()->getSettingValue<std::string>("macro_folder");
    if (!configured.empty()) return configured;
    // xdBot's mod.json declares {gd_dir}/macros as its default folder.
    return (dirs::getGameDir() / "macros").string();
}

MacroTapPopup* MacroTapPopup::create() {
    auto ret = new MacroTapPopup();
    if (ret->initAnchored(260.f, 190.f)) { ret->autorelease(); return ret; }
    delete ret; return nullptr;
}

bool MacroTapPopup::setup() {
    auto win = CCDirector::sharedDirector()->getWinSize();
    auto title = CCLabelBMFont::create("MacroTap", "bigFont.fnt");
    title->setPosition({m_size.width / 2, m_size.height - 25});
    m_mainLayer->addChild(title);

    auto folderLabel = CCLabelBMFont::create("Macro folder:", "goldFont.fnt");
    folderLabel->setScale(.5f);
    folderLabel->setAnchorPoint({0, .5f});
    folderLabel->setPosition({18, m_size.height - 65});
    m_mainLayer->addChild(folderLabel);

    auto path = macroDirectory();
    std::string selected = Mod::get()->getSettingValue<std::string>("selected_macro");
    std::string label = selected.empty() ? "Choose macro" : fs::path(selected).filename().string();
    auto itemLabel = CCLabelBMFont::create(label.c_str(), "bigFont.fnt");
    itemLabel->setScale(.45f);
    auto item = CCMenuItemSpriteExtra::create(itemLabel, this, menu_selector(MacroTapPopup::onClose));
    item->setPosition({m_size.width / 2, m_size.height - 105});
    m_buttonMenu->addChild(item);

    auto status = CCLabelBMFont::create(
        XDBotBridge::isAvailable() ? "xdBot bridge: ready" : "xdBot bridge: not connected",
        "chatFont.fnt");
    status->setScale(.42f);
    status->setPosition({m_size.width / 2, 35});
    m_mainLayer->addChild(status);

    // TODO: replace the placeholder row above with a native Geode file-list
    // popup (iterate regular files in path, filter supported xdBot macro files,
    // persist selected absolute path). Keep the path shared with xdBot.
    return true;
}

class $modify(MacroTapPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        auto label = CCLabelBMFont::create("MT", "bigFont.fnt");
        label->setScale(.55f);
        auto item = CCMenuItemSpriteExtra::create(label, this, menu_selector(MacroTapPauseLayer::openMacroTap));
        item->setID("macrotap-open-button");
        item->setPosition({m_buttonMenu->getContentSize().width - 25.f, 25.f});
        m_buttonMenu->addChild(item);
    }
    void openMacroTap(CCObject*) { MacroTapPopup::create()->show(); }
};

MacroTapOverlay* MacroTapOverlay::create() {
    auto ret = new MacroTapOverlay();
    if (ret->init()) { ret->autorelease(); return ret; }
    delete ret; return nullptr;
}

bool MacroTapOverlay::init() {
    if (!CCNode::init()) return false;
    setID("macrotap-hit-area");
    setContentSize({64.f, 64.f});
    setAnchorPoint({.5f, .5f});
    auto x = Mod::get()->getSettingValue<float>("button_x");
    auto y = Mod::get()->getSettingValue<float>("button_y");
    auto size = CCDirector::sharedDirector()->getWinSize();
    setPosition({size.width * x, size.height * y});
    setScale(Mod::get()->getSettingValue<float>("button_scale"));

    // Transparent touch target; no visible label or status toast in gameplay.
    auto hit = CCMenu::create();
    hit->setPosition({0, 0});
    auto sprite = CCSprite::create();
    sprite->setTextureRect({0, 0, 64, 64});
    sprite->setOpacity(0);
    auto button = CCMenuItemSpriteExtra::create(sprite, this, menu_selector(MacroTapOverlay::onTap));
    hit->addChild(button);
    addChild(hit);
    return true;
}

void MacroTapOverlay::onTap(CCObject*) {
    auto selected = Mod::get()->getSettingValue<std::string>("selected_macro");
    if (selected.empty()) return;
    // Silent by design. Playback only runs once a supported xdBot bridge exists.
    if (!XDBotBridge::isAvailable()) return;
    XDBotBridge::togglePlayback();
}

class $modify(MacroTapPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;
        auto overlay = MacroTapOverlay::create();
        if (overlay) addChild(overlay, 100000);
        return true;
    }
};
