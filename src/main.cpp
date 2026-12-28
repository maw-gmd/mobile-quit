#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(QuitMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto winSize = CCDirector::get()->getWinSize();
        auto sprite = CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png");
        sprite->setScale(1.1f);

        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(QuitMenuLayer::onMobileQuit)
        );
        button->setID("quit-button"_spr);

        auto menu = CCMenu::createWithItem(button);
        menu->setPosition({ 25.f, winSize.height - 25.f });
        menu->setID("quit-menu"_spr);
        this->addChild(menu, 10);
        return true;
    }

    void onMobileQuit(CCObject*) {
        createQuickPopup(
            "Quit Game", "Save and quit Geometry Dash?",
            "Cancel", "Quit",
            [](auto, bool quit) {
                if (quit) utils::game::exit(true);
            }
        );
    }
};
