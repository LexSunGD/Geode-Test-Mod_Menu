#pragma once

#include <Geode/ui/Popup.hpp>
#include <string>
#include <vector>

struct DummyOption {
    std::string id;
    std::string name;
    std::string info;      // Vacío = sin icono (i)
    bool defaultState = false;
};

struct DummySegment {
    std::string title;
    std::vector<DummyOption> options;
};

class PauseModMenu : public geode::Popup {
protected:
    static constexpr int ITEMS_PER_PAGE = 10; // 2 columnas x 5 filas

    std::vector<DummySegment> m_segments;
    int m_activeSegment = 0;
    int m_activePage = 0;

    // Almacena los textos de info de la página actual para evitar punteros manuales
    std::vector<std::pair<std::string, std::string>> m_currentPageInfos;

    cocos2d::CCNode* m_pageContainer = nullptr;
    std::vector<CCMenuItemSpriteExtra*> m_segmentButtons;
    CCMenuItemSpriteExtra* m_prevPageBtn = nullptr;
    CCMenuItemSpriteExtra* m_nextPageBtn = nullptr;
    CCLabelBMFont* m_pageCounterLabel = nullptr;

    bool init(std::vector<DummySegment> segments);
    void buildSegmentTabs();
    void refreshSegmentStyles();
    void rebuildOptionsPage();

    void onSelectSegment(cocos2d::CCObject* sender);
    void onPrevPage(cocos2d::CCObject* sender);
    void onNextPage(cocos2d::CCObject* sender);
    void onToggleCheck(cocos2d::CCObject* sender);
    void onShowInfo(cocos2d::CCObject* sender);

public:
    static PauseModMenu* create(std::vector<DummySegment> segments);
};
