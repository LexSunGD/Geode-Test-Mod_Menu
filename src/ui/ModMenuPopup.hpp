#pragma once

#include <Geode/binding/FLAlertLayer.hpp>
#include <Geode/ui/Popup.hpp>
#include <string>
#include <utility>
#include <vector>

struct ModOption {
    std::string id;
    std::string name;
    std::string info;
    bool defaultState = false;
    bool isCheat = false;
};

struct ModTab {
    std::string title;
    std::vector<ModOption> options;
};

class ModMenuPopup : public geode::Popup, public FLAlertLayerProtocol {
protected:
    enum class ResetMode {
        None,
        All,
        Tab,
        Cheats
    };

    static constexpr int ITEMS_PER_PAGE = 10;

    std::vector<ModTab> m_tabs;
    int m_activeTab = 0;
    int m_activePage = 0;
    ResetMode m_pendingResetMode = ResetMode::None;

    std::vector<std::pair<std::string, std::string>> m_currentPageInfos;

    cocos2d::CCNode* m_pageContainer = nullptr;
    std::vector<CCMenuItemSpriteExtra*> m_tabButtons;
    CCMenuItemSpriteExtra* m_prevPageBtn = nullptr;
    CCMenuItemSpriteExtra* m_nextPageBtn = nullptr;
    cocos2d::CCLabelBMFont* m_pageCounterLabel = nullptr;

    bool init(std::vector<ModTab> tabs);
    void buildTabs();
    void refreshTabStyles();
    void rebuildOptionsPage();

    void onSelectTab(cocos2d::CCObject* sender);
    void onPrevPage(cocos2d::CCObject* sender);
    void onNextPage(cocos2d::CCObject* sender);
    void onResetAllDefaults(cocos2d::CCObject* sender);
    void onResetTabDefaults(cocos2d::CCObject* sender);
    void onDisableCheats(cocos2d::CCObject* sender);
    void FLAlert_Clicked(FLAlertLayer* layer, bool btn2) override;
    void onToggleCheck(cocos2d::CCObject* sender);
    void onShowInfo(cocos2d::CCObject* sender);

public:
    static ModMenuPopup* create(std::vector<ModTab> tabs);
};
