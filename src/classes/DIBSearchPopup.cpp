#include "DIBSearchPopup.hpp"
#include "../DemonsInBetween.hpp"
#include <Geode/cocos/layers_scenes_transitions_nodes/CCTransition.h>
#include <jasmine/mod.hpp>
#include <jasmine/nodes.hpp>
#include <jasmine/setting.hpp>

using namespace geode::prelude;
using namespace jasmine::mod;
using namespace jasmine::nodes;

DIBSearchPopup* DIBSearchPopup::create() {
    auto ret = new DIBSearchPopup();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool DIBSearchPopup::init() {
    auto enableExtraDifficulties = jasmine::setting::getValue<bool>("enable-extra-difficulties");
    if (!Popup::init(enableExtraDifficulties ? 370.0f : 350.0f, 280.0f)) return false;

    setID("DIBSearchPopup");
    setTitle("Quick Search");
    m_title->setID("quick-search-title");
    m_mainLayer->setID("main-layer");
    m_buttonMenu->setID("button-menu");
    m_bgSprite->setID("background");
    m_closeBtn->setID("close-button");
    m_noElasticity = true;

    if (enableExtraDifficulties) fullInit();
    else compactInit();

    return true;
}

void DIBSearchPopup::compactInit() {
    auto table = TableNode::create(5, 4, 350.0f, 290.0f, "search-button-row");
    table->setPosition({ 175.0f, 130.0f });
    table->setID("search-buttons");
    m_mainLayer->addChild(table);

    for (int i = 1; i < 21; i++) {
        auto button = CCMenuItemSpriteExtra::create(
            CCSprite::createWithSpriteFrameName(fmt::format("DIB_{:02d}_btn2_001.png"_spr, i).c_str()),
            this, menu_selector(DIBSearchPopup::onSearch)
        );
        button->setTag(i);
        button->setID(fmt::format("search-button-{}", i));
        table->addButton(button);
    }

    table->updateAllLayouts();
}

void DIBSearchPopup::fullInit() {
    auto table = TableNode::create(6, 5, 400.0f, 290.0f, "search-button-row");
    table->setPosition({ 185.0f, 130.0f });
    table->setScale(0.825f);
    table->setID("search-buttons");
    m_mainLayer->addChild(table);

    for (int i = 1; i < 31; i++) {
        auto button = CCMenuItemSpriteExtra::create(
            CCSprite::createWithSpriteFrameName(fmt::format("DIB_{:02d}_btn2_001.png"_spr, i).c_str()),
            this, menu_selector(DIBSearchPopup::onSearch)
        );
        button->setTag(i);
        button->setID(fmt::format("search-button-{}", i));
        table->addButton(button);
    }

    table->updateAllLayouts();
}

void DIBSearchPopup::onSearch(CCObject* sender) {
    if (auto scene = DemonsInBetween::browseScene(sender->getTag())) {
        CCDirector::get()->pushScene(CCTransitionFade::create(0.5f, scene));
    }
}
