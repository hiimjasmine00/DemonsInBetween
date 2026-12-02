#include "../DemonsInBetween.hpp"
#include <Geode/binding/SetIDPopup.hpp>
#include <Geode/modify/LevelBrowserLayer.hpp>
#include <Geode/utils/random.hpp>
#include <jasmine/search.hpp>
#include <jasmine/setting.hpp>

using namespace geode::prelude;
class $modify(DIBLevelBrowserLayer, LevelBrowserLayer) {
    struct Fields {
        int m_difficulty = 0;
        int m_searchSize = 0;
        int m_maxPage = 0;
        int m_currentPage = 0;
        std::vector<std::string> m_levels;
    };

    static void onModify(ModifyBase<ModifyDerive<DIBLevelBrowserLayer, LevelBrowserLayer>>& self) {
        (void)self.setHookPriorityAfterPost("LevelBrowserLayer::init", "cvolton.betterinfo");
        (void)self.setHookPriorityAfterPost("LevelBrowserLayer::setupPageInfo", "cvolton.betterinfo");
        (void)self.setHookPriorityAfterPost("LevelBrowserLayer::loadPage", "cvolton.betterinfo");
        for (auto& [name, hook] : self.m_hooks) {
            hook->setAutoEnable(DemonsInBetween::enabled);
        }
    }

    bool init(GJSearchObject* searchObject) {
        if (!LevelBrowserLayer::init(searchObject)) return false;

        if (m_fields->m_difficulty <= 0) return true;

        if (auto pageMenu = getChildByID("page-menu")) {
            if (auto randomButton = static_cast<CCMenuItem*>(pageMenu->getChildByID("cvolton.betterinfo/random-button"))) {
                randomButton->m_pfnSelector = menu_selector(DIBLevelBrowserLayer::onBetterInfoRandom);
            }
            if (auto lastButton = static_cast<CCMenuItem*>(pageMenu->getChildByID("cvolton.betterinfo/last-button"))) {
                lastButton->m_pfnSelector = menu_selector(DIBLevelBrowserLayer::onBetterInfoLast);
            }
        }
        if (auto searchMenu = getChildByID("search-menu")) {
            if (auto firstButton = static_cast<CCMenuItem*>(searchMenu->getChildByID("cvolton.betterinfo/first-button"))) {
                firstButton->m_pfnSelector = menu_selector(DIBLevelBrowserLayer::onBetterInfoFirst);
            }
        }

        updatePageButtons();

        return true;
    }

    void loadCurrentPage() {
        auto f = m_fields.self();
        auto& levels = f->m_levels;
        auto page = f->m_currentPage;
        loadPage(jasmine::search::getObject(levels.begin() + page * 10, std::min(levels.end(), levels.begin() + (page + 1) * 10)));
    }

    void onBetterInfoRandom(CCObject* sender) {
        auto f = m_fields.self();
        if (f->m_difficulty <= 0) return;

        f->m_currentPage = random::generate(0, f->m_maxPage);
        loadCurrentPage();
    }

    void onBetterInfoLast(CCObject* sender) {
        auto f = m_fields.self();
        if (f->m_difficulty <= 0) return;

        f->m_currentPage = f->m_maxPage;
        loadCurrentPage();
    }

    void onBetterInfoFirst(CCObject* sender) {
        auto f = m_fields.self();
        if (f->m_difficulty <= 0) return;

        f->m_currentPage = 0;
        loadCurrentPage();
    }

    void updatePageButtons() {
        auto f = m_fields.self();
        if (f->m_difficulty <= 0) return;

        if (m_leftArrow) m_leftArrow->setVisible(f->m_currentPage > 0);
        if (m_rightArrow) m_rightArrow->setVisible(f->m_currentPage < f->m_maxPage);
        if (m_pageBtn) m_pageBtn->setVisible(f->m_maxPage > 10);
        if (m_refreshBtn) m_refreshBtn->setVisible(false);

        if (auto pageMenu = getChildByID("page-menu")) {
            if (auto randomButton = pageMenu->getChildByID("cvolton.betterinfo/random-button")) {
                randomButton->setVisible(f->m_maxPage > 10);
            }
            if (auto lastButton = pageMenu->getChildByID("cvolton.betterinfo/last-button")) {
                lastButton->setVisible(f->m_currentPage < f->m_maxPage);
            }
        }
        if (auto searchMenu = getChildByID("search-menu")) {
            if (auto firstButton = searchMenu->getChildByID("cvolton.betterinfo/first-button")) {
                firstButton->setVisible(f->m_currentPage > 0);
            }
        }
    }

    void loadPage(GJSearchObject* searchObject) {
        LevelBrowserLayer::loadPage(searchObject);

        if (m_fields->m_difficulty <= 0) return;

        updatePageButtons();
    }

    void loadLevelsFinished(CCArray* levels, const char* key, int type) override {
        LevelBrowserLayer::loadLevelsFinished(levels, key, type);

        if (m_fields->m_difficulty <= 0) return;

        updatePageButtons();
    }

    void setupPageInfo(std::string pageInfo, const char* key) override {
        LevelBrowserLayer::setupPageInfo(pageInfo, key);

        auto f = m_fields.self();
        if (f->m_difficulty <= 0) return;

        m_countText->setString(fmt::format("{} to {} of {}",
            f->m_currentPage * 10 + 1, std::min(f->m_searchSize, (f->m_currentPage + 1) * 10), f->m_searchSize).c_str());
        m_countText->limitLabelWidth(100.0f, 0.6f, 0.0f);
        m_pageText->setString(fmt::to_string(f->m_currentPage + 1).c_str());
        m_pageText->limitLabelWidth(32.0f, 0.8f, 0.0f);

        updatePageButtons();
    }

    void setIDPopupClosed(SetIDPopup* popup, int page) override {
        LevelBrowserLayer::setIDPopupClosed(popup, page);

        auto f = m_fields.self();
        if (f->m_difficulty <= 0 || popup->getTag() == 4) return;

        f->m_currentPage = std::min(page - 1, f->m_maxPage);
        loadCurrentPage();
    }

    void onGoToPage(CCObject* sender) {
        LevelBrowserLayer::onGoToPage(sender);

        auto f = m_fields.self();
        if (f->m_difficulty <= 0) return;

        if (auto popup = CCScene::get()->getChildByType<SetIDPopup>(0)) {
            popup->m_value = f->m_currentPage + 1;
            popup->updateTextInputLabel();
        }
    }

    void onNextPage(CCObject* sender) {
        LevelBrowserLayer::onNextPage(sender);

        auto f = m_fields.self();
        if (f->m_difficulty <= 0) return;

        f->m_currentPage++;
        loadCurrentPage();
    }

    void onPrevPage(CCObject* sender) {
        LevelBrowserLayer::onPrevPage(sender);

        auto f = m_fields.self();
        if (f->m_difficulty <= 0) return;

        f->m_currentPage--;
        loadCurrentPage();
    }
#ifdef GEODE_IS_MACOS // In the Geometry Dash binary for macOS, onNextPage and onPrevPage are inlined into keyDown
    void keyDown(enumKeyCodes key, double timestamp) override {
        LevelBrowserLayer::keyDown(key, timestamp);

        auto f = m_fields.self();
        if (f->m_difficulty <= 0) return;

        switch (key) {
            case KEY_Left: case CONTROLLER_Left:
                if (m_leftArrow && m_leftArrow->isVisible() && m_leftArrow->isEnabled()) {
                    f->m_currentPage--;
                    loadCurrentPage();
                }
                break;
            case KEY_Right: case CONTROLLER_Right:
                if (m_rightArrow && m_rightArrow->isVisible() && m_rightArrow->isEnabled()) {
                    f->m_currentPage++;
                    loadCurrentPage();
                }
                break;
            default:
                break;
        }
    }
#endif
};

// Devilish activities
CCScene* DemonsInBetween::browseScene(int difficulty) {
    auto scene = CCScene::create();
    auto layer = static_cast<DIBLevelBrowserLayer*>(new LevelBrowserLayer());
    auto f = layer->m_fields.self();
    f->m_difficulty = difficulty;
    auto& levels = f->m_levels;
    if (difficulty >= 20 && !jasmine::setting::getValue<bool>("enable-extra-difficulties")) {
        for (auto& [id, demon] : gddl) {
            if (demon.difficulty >= 20) levels.push_back(fmt::to_string(id));
        }
    }
    else {
        for (auto& [id, demon] : gddl) {
            if (demon.difficulty == difficulty) levels.push_back(fmt::to_string(id));
        }
    }
    f->m_searchSize = levels.size();
    f->m_maxPage = (levels.size() - 1) / 10;
    if (layer->init(jasmine::search::getObject(levels.begin(), std::min(levels.end(), levels.begin() + 10)))) {
        layer->autorelease();
        scene->addChild(layer);
        return scene;
    }
    delete layer;
    return nullptr;
}
