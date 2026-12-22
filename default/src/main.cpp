#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/ui/Popup.hpp>

using namespace geode::prelude;

bool g_noclip = false;
bool g_unlockAll = false;
bool g_halfSpeed = false;

class SkyMenuPopup : public geode::Popup {
protected:
    bool init() override {
        if (!Popup::init(300.f, 220.f)) return false;

        this->setTitle("Sky Menu");

        auto menu = CCMenu::create();
        menu->setContentSize({260.f, 160.f});
        menu->setPosition(m_mainLayer->getContentSize() / 2);
        m_mainLayer->addChild(menu);

        // 1. Noclip
        auto noclipToggle = CCMenuItemToggler::createWithStandardSprites(
            this, menu_selector(SkyMenuPopup::onToggleNoclip), 0.8f
        );
        noclipToggle->toggle(g_noclip);
        noclipToggle->setPosition({-80.f, 40.f});
        menu->addChild(noclipToggle);

        auto noclipLabel = CCLabelBMFont::create("Noclip", "bigFont.fnt");
        noclipLabel->setScale(0.5f);
        noclipLabel->setAnchorPoint({0.f, 0.5f});
        noclipLabel->setPosition({-55.f, 40.f});
        menu->addChild(noclipLabel);

        // 2. Unlock All
        auto unlockToggle = CCMenuItemToggler::createWithStandardSprites(
            this, menu_selector(SkyMenuPopup::onToggleUnlock), 0.8f
        );
        unlockToggle->toggle(g_unlockAll);
        unlockToggle->setPosition({-80.f, 0.f});
        menu->addChild(unlockToggle);

        auto unlockLabel = CCLabelBMFont::create("Unlock All Icons", "bigFont.fnt");
        unlockLabel->setScale(0.5f);
        unlockLabel->setAnchorPoint({0.f, 0.5f});
        unlockLabel->setPosition({-55.f, 0.f});
        menu->addChild(unlockLabel);

        // 3. Speedhack 0.5x
        auto speedToggle = CCMenuItemToggler::createWithStandardSprites(
            this, menu_selector(SkyMenuPopup::onToggleSpeed), 0.8f
        );
        speedToggle->toggle(g_halfSpeed);
        speedToggle->setPosition({-80.f, -40.f});
        menu->addChild(speedToggle);

        auto speedLabel = CCLabelBMFont::create("Speedhack 0.5x", "bigFont.fnt");
        speedLabel->setScale(0.5f);
        speedLabel->setAnchorPoint({0.f, 0.5f});
        speedLabel->setPosition({-55.f, -40.f});
        menu->addChild(speedLabel);

        return true;
    }

    void onToggleNoclip(CCObject*) { g_noclip = !g_noclip; }
    void onToggleUnlock(CCObject*) { g_unlockAll = !g_unlockAll; }
    void onToggleSpeed(CCObject*) {
        g_halfSpeed = !g_halfSpeed;
        CCDirector::sharedDirector()->getScheduler()->setTimeScale(g_halfSpeed ? 0.5f : 1.0f);
    }

public:
    static SkyMenuPopup* create() {
        auto ret = new SkyMenuPopup();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto btnSprite = CircleButtonSprite::createWithSpriteFrameName(
            "GJ_optionsBtn_001.png", 1.f, CircleBaseColor::Blue, CircleBaseSize::Medium
        );
        auto btn = CCMenuItemSpriteExtra::create(
            btnSprite, this, menu_selector(MyMenuLayer::onOpenMenu)
        );

        auto menu = this->getChildByID("bottom-menu");
        if (menu) {
            menu->addChild(btn);
            menu->updateLayout();
        }
        return true;
    }

    void onOpenMenu(CCObject*) {
        SkyMenuPopup::create()->show();
    }
};

class $modify(MyPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto btnSprite = CircleButtonSprite::createWithSpriteFrameName(
            "GJ_optionsBtn_001.png", 1.f, CircleBaseColor::Blue, CircleBaseSize::Small
        );
        auto btn = CCMenuItemSpriteExtra::create(
            btnSprite, this, menu_selector(MyPauseLayer::onOpenMenu)
        );

        auto menu = this->getChildByID("left-button-menu");
        if (menu) {
            menu->addChild(btn);
            menu->updateLayout();
        }
    }

    void onOpenMenu(CCObject*) {
        SkyMenuPopup::create()->show();
    }
};

class $modify(MyPlayLayer, PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* obj) {
        if (g_noclip && obj != m_anticheatSpike) {
            return;
        }
        PlayLayer::destroyPlayer(player, obj);
    }
};

class $modify(MyGameManager, GameManager) {
    bool isIconUnlocked(int id, IconType type) {
        if (g_unlockAll) return true;
        return GameManager::isIconUnlocked(id, type);
    }

    bool isColorUnlocked(int id, UnlockType type) {
        if (g_unlockAll) return true;
        return GameManager::isColorUnlocked(id, type);
    }
};
