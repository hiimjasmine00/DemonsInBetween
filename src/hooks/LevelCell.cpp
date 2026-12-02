#include "../DemonsInBetween.hpp"
#include <Geode/binding/GJDifficultySprite.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/modify/LevelCell.hpp>
#include <jasmine/hook.hpp>
#include <jasmine/setting.hpp>

using namespace geode::prelude;

class $modify(DIBLevelCell, LevelCell) {
    static void onModify(ModifyBase<ModifyDerive<DIBLevelCell, LevelCell>>& self) {
        (void)self.setHookPriorityAfterPost("LevelCell::loadFromLevel", "itzkiba.grandpa_demon");
        (void)self.setHookPriorityAfterPost("LevelCell::loadFromLevel", "minemaker0430.gddp_integration");
        jasmine::hook::get(self.m_hooks, "LevelCell::loadFromLevel",
            DemonsInBetween::enabled && jasmine::setting::getValue<bool>("enable-difficulties"));
    }

    void loadFromLevel(GJGameLevel* level) {
        LevelCell::loadFromLevel(level);

        if (level->m_stars.value() < 10) return;

        auto difficultyContainer = m_mainLayer->getChildByID("difficulty-container");
        if (!difficultyContainer) difficultyContainer = m_mainLayer->getChildByID("grd-demon-icon-layer");
        if (!difficultyContainer) return;

        auto difficultySprite = static_cast<CCNodeRGBA*>(difficultyContainer->getChildByID("difficulty-sprite"));
        if (!difficultySprite) return;

        if (auto demon = DemonsInBetween::demonForLevel(level->m_levelID.value())) {
            auto gddpDifficulty = difficultyContainer->getChildByID("gddp-difficulty");
            if (gddpDifficulty && !jasmine::setting::getValue<bool>("gddp-integration-override")) return;
            else if (gddpDifficulty) gddpDifficulty->setVisible(false);

            if (auto grdDifficulty = difficultyContainer->getChildByID("grd-difficulty")) {
                if (jasmine::setting::getValue<bool>("grandpa-demon-override")) {
                    grdDifficulty->setVisible(false);
                    if (auto grdInfinity = difficultyContainer->getChildByID("grd-infinity")) grdInfinity->setVisible(false);
                }
                else return;
            }

            difficultyContainer->addChild(DemonsInBetween::spriteForDifficulty(
                difficultySprite->getPosition(),
                jasmine::setting::getValue<bool>("enable-extra-difficulties") ? demon->difficulty : std::min(demon->difficulty, 20),
                GJDifficultyName::Short,
                DemonsInBetween::stateForLevel(m_level)
            ), 3);
            difficultySprite->setOpacity(0);
        }
    }
};
