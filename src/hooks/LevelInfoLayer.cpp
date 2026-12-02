#include "../DemonsInBetween.hpp"
#include <Geode/binding/FLAlertLayer.hpp>
#include <Geode/binding/GJDifficultySprite.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/ui/BasedButtonSprite.hpp>
#include <jasmine/hook.hpp>
#include <jasmine/setting.hpp>

using namespace geode::prelude;

constexpr std::array difficulties = {
    "Unknown Demon", "Free Demon", "Peaceful Demon", "Simple Demon", "Easy Demon", "Casual Demon", "Mild Demon",
    "Medium Demon", "Normal Demon", "Moderate Demon", "Tricky Demon", "Hard Demon", "Harder Demon", "Tough Demon",
    "Wild Demon", "Insane Demon", "Cruel Demon", "Crazy Demon", "Bizarre Demon", "Brutal Demon", "Extreme Demon",
    "Radical Demon", "Supreme Demon", "Ultimate Demon", "Horrendous Demon", "Inhumane Demon", "Slaughter Demon",
    "Apocalyptic Demon", "Divine Demon", "Silent Demon", "Infinite Demon"
};
constexpr std::array originalDifficulties = {
    "Hard Demon", "Unknown Demon", "Unknown Demon", "Easy Demon", "Medium Demon", "Insane Demon", "Extreme Demon"
};

class $modify(DIBLevelInfoLayer, LevelInfoLayer) {
    static void onModify(ModifyBase<ModifyDerive<DIBLevelInfoLayer, LevelInfoLayer>>& self) {
        (void)self.setHookPriorityAfterPost("LevelInfoLayer::init", "itzkiba.grandpa_demon");
        (void)self.setHookPriorityAfterPost("LevelInfoLayer::init", "minemaker0430.gddp_integration");
        jasmine::hook::get(self.m_hooks, "LevelInfoLayer::init", DemonsInBetween::enabled);
    }

    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;

        if (level->m_stars.value() < 10) return true;

        auto levelID = level->m_levelID.value();
        auto demon = DemonsInBetween::demonForLevel(levelID);
        if (!demon) return true;

        auto demonDifficulty = jasmine::setting::getValue<bool>("enable-extra-difficulties") ? demon->difficulty : std::min(demon->difficulty, 20);

        auto demonInfoButton = CCMenuItemSpriteExtra::create(
            CircleButtonSprite::createWithSpriteFrameName(fmt::format("DIB_{:02d}_001.png"_spr, demonDifficulty).c_str()),
            this, menu_selector(DIBLevelInfoLayer::onDemonInfo)
        );
        demonInfoButton->setID("demon-info-button"_spr);
        auto leftSideMenu = getChildByID("left-side-menu");
        leftSideMenu->addChild(demonInfoButton);
        leftSideMenu->updateLayout();

        if (jasmine::setting::getValue<bool>("enable-difficulties")) {
            if (auto grdDifficulty = getChildByID("grd-difficulty")) {
                if (jasmine::setting::getValue<bool>("grandpa-demon-override")) {
                    grdDifficulty->setVisible(false);
                    if (auto grdInfinity = getChildByID("grd-infinity")) grdInfinity->setVisible(false);
                }
                else return true;
            }
            else if (auto gddpDifficulty = getChildByID("gddp-difficulty")) {
                if (jasmine::setting::getValue<bool>("gddp-integration-override")) gddpDifficulty->setVisible(false);
                else return true;
            }

            addChild(DemonsInBetween::spriteForDifficulty(m_difficultySprite->getPosition(),
                demonDifficulty, GJDifficultyName::Long, DemonsInBetween::stateForLevel(m_level)), 3);
            m_difficultySprite->setOpacity(0);
        }

        return true;
    }

    void onDemonInfo(CCObject* sender) {
        auto demon = DemonsInBetween::demonForLevel(m_level->m_levelID.value());
        if (!demon) return;

        auto demonDifficulty = jasmine::setting::getValue<bool>("enable-extra-difficulties") ? demon->difficulty : std::min(demon->difficulty, 20);

        FLAlertLayer::create("Demon Info", fmt::format(
            "<cy>{}</c>\n"
            "<cg>Tier</c>: {}\n"
            "<cl>Enjoyment</c>: {}\n"
            "<cp>Difficulty</c>: {}\n"
            "<co>Original Difficulty</c>: {}",
            m_level->m_levelName,
            round(demon->tier * 100.0) / 100.0,
            demon->enjoyment >= 0.0 ? fmt::to_string(round(demon->enjoyment * 100.0) / 100.0) : "N/A",
            demonDifficulty < difficulties.size() ? difficulties[demonDifficulty] : "Unknown Demon",
            m_level->m_demonDifficulty < originalDifficulties.size() ? originalDifficulties[m_level->m_demonDifficulty] : "Unknown Demon"
        ), "OK")->show();
    }
};
