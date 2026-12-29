#include "PauseModMenu.hpp"
#include <Geode/Geode.hpp>
#include <algorithm>
#include <cmath>

using namespace geode::prelude;

bool PauseModMenu::init(std::vector<ModTab> tabs) {
    m_tabs = std::move(tabs);

    if (!Popup::init(470.f, 295.f)) {
        return false;
    }

    this->setTitle("PAUSE MOD MENU");

    auto panelSize = m_mainLayer->getContentSize();

    m_pageContainer = CCNode::create();
    m_pageContainer->setContentSize(panelSize);
    m_mainLayer->addChild(m_pageContainer);

    buildTabs();

    auto navMenu = CCMenu::create();
    navMenu->setPosition({0.f, 0.f});
    m_mainLayer->addChild(navMenu);

    auto prevSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
    prevSpr->setScale(0.65f);
    m_prevPageBtn = CCMenuItemSpriteExtra::create(
        prevSpr, this, menu_selector(PauseModMenu::onPrevPage)
    );
    m_prevPageBtn->setPosition({panelSize.width * 0.5f - 75.f, 24.f});
    navMenu->addChild(m_prevPageBtn);

    m_pageCounterLabel = CCLabelBMFont::create("1 / 1", "bigFont.fnt");
    m_pageCounterLabel->setScale(0.45f);
    m_pageCounterLabel->setPosition({panelSize.width * 0.5f, 24.f});
    m_mainLayer->addChild(m_pageCounterLabel);

    auto nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
    nextSpr->setFlipX(true);
    nextSpr->setScale(0.65f);
    m_nextPageBtn = CCMenuItemSpriteExtra::create(
        nextSpr, this, menu_selector(PauseModMenu::onNextPage)
    );
    m_nextPageBtn->setPosition({panelSize.width * 0.5f + 75.f, 24.f});
    navMenu->addChild(m_nextPageBtn);

    rebuildOptionsPage();
    return true;
}

void PauseModMenu::buildTabs() {
    auto panelSize = m_mainLayer->getContentSize();
    auto tabMenu = CCMenu::create();
    tabMenu->setPosition({panelSize.width * 0.5f, panelSize.height - 48.f});
    m_mainLayer->addChild(tabMenu);

    for (size_t i = 0; i < m_tabs.size(); ++i) {
        const char* spriteName = (static_cast<int>(i) == m_activeTab)
            ? "GJ_button_02.png"
            : "GJ_button_01.png";

        auto bg = extension::CCScale9Sprite::create(spriteName);
        bg->setContentSize({70.f, 26.f});

        auto title = CCLabelBMFont::create(m_tabs[i].title.c_str(), "bigFont.fnt");
        title->setScale(0.35f);
        title->setPosition(bg->getContentSize() * 0.5f);
        bg->addChild(title);

        auto btn = CCMenuItemSpriteExtra::create(
            bg, this, menu_selector(PauseModMenu::onSelectTab)
        );
        btn->setTag(static_cast<int>(i));
        btn->setUserObject(bg);
        tabMenu->addChild(btn);
        m_tabButtons.push_back(btn);
    }

    tabMenu->alignItemsHorizontallyWithPadding(6.f);
}

void PauseModMenu::refreshTabStyles() {
    for (size_t i = 0; i < m_tabButtons.size(); ++i) {
        auto btn = m_tabButtons[i];
        bool selected = (static_cast<int>(i) == m_activeTab);
        const char* spriteName = selected ? "GJ_button_02.png" : "GJ_button_01.png";

        auto bg = extension::CCScale9Sprite::create(spriteName);
        bg->setContentSize({70.f, 26.f});

        auto title = CCLabelBMFont::create(m_tabs[i].title.c_str(), "bigFont.fnt");
        title->setScale(0.35f);
        title->setPosition(bg->getContentSize() * 0.5f);
        bg->addChild(title);

        btn->setNormalImage(bg);
        btn->setUserObject(bg);
    }
}

void PauseModMenu::rebuildOptionsPage() {
    m_pageContainer->removeAllChildren();
    m_currentPageInfos.clear();
    refreshTabStyles();

    if (m_tabs.empty()) {
        return;
    }

    const auto& options = m_tabs[m_activeTab].options;
    int totalPages = std::max(
        1, static_cast<int>(std::ceil(options.size() / static_cast<double>(ITEMS_PER_PAGE)))
    );
    m_activePage = std::clamp(m_activePage, 0, totalPages - 1);

    int startIdx = m_activePage * ITEMS_PER_PAGE;
    int endIdx = std::min(static_cast<int>(options.size()), startIdx + ITEMS_PER_PAGE);

    auto panelSize = m_mainLayer->getContentSize();
    auto listMenu = CCMenu::create();
    listMenu->setPosition({0.f, 0.f});
    m_pageContainer->addChild(listMenu);

    const float colX[2] = { 46.f, panelSize.width * 0.5f + 16.f };
    const float topY = panelSize.height - 90.f;
    const float rowSpacing = 36.f;
    const float checkScale = 0.75f; // Ajusta aquí el tamaño de los checks

    for (int i = startIdx; i < endIdx; ++i) {
        int localIdx = i - startIdx;
        int col = localIdx / 5;
        int row = localIdx % 5;

        float x = colX[col];
        float y = topY - row * rowSpacing;

        const auto& opt = options[i];
        bool checked = Mod::get()->getSavedValue<bool>(opt.id, opt.defaultState);

        if (!opt.info.empty()) {
            int infoIdx = static_cast<int>(m_currentPageInfos.size());
            m_currentPageInfos.push_back({ opt.name, opt.info });

            auto infoSpr = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
            infoSpr->setScale(0.55f);

            auto infoBtn = CCMenuItemSpriteExtra::create(
                infoSpr, this, menu_selector(PauseModMenu::onShowInfo)
            );
            infoBtn->setTag(infoIdx);
            infoBtn->setPosition({x, y + 14.f});
            listMenu->addChild(infoBtn);
        }

        auto offSpr = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
        auto onSpr  = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
        offSpr->setScale(checkScale);
        onSpr->setScale(checkScale);

        auto toggle = CCMenuItemToggler::create(
            offSpr, onSpr, this, menu_selector(PauseModMenu::onToggleCheck)
        );
        toggle->toggle(checked);
        toggle->setTag(i);
        toggle->setPosition({x + 18.f, y});
        listMenu->addChild(toggle);

        auto label = CCLabelBMFont::create(opt.name.c_str(), "bigFont.fnt");
        label->setScale(0.41f);
        label->setAnchorPoint({0.f, 0.5f});
        label->setPosition({x + 40.f, y});
        m_pageContainer->addChild(label);
    }

    bool showPaging = totalPages > 1;
    m_prevPageBtn->setVisible(showPaging);
    m_nextPageBtn->setVisible(showPaging);
    m_pageCounterLabel->setVisible(showPaging);

    m_pageCounterLabel->setString(
        fmt::format("{} / {}", m_activePage + 1, totalPages).c_str()
    );
    m_prevPageBtn->setEnabled(m_activePage > 0);
    m_nextPageBtn->setEnabled(m_activePage < totalPages - 1);
}

void PauseModMenu::onSelectTab(CCObject* sender) {
    m_activeTab = sender->getTag();
    m_activePage = 0;
    rebuildOptionsPage();
}

void PauseModMenu::onPrevPage(CCObject*) {
    if (m_activePage > 0) {
        --m_activePage;
        rebuildOptionsPage();
    }
}

void PauseModMenu::onNextPage(CCObject*) {
    ++m_activePage;
    rebuildOptionsPage();
}

void PauseModMenu::onToggleCheck(CCObject* sender) {
    auto toggle = static_cast<CCMenuItemToggler*>(sender);
    int optIndex = toggle->getTag();

    if (m_activeTab < 0 || m_activeTab >= static_cast<int>(m_tabs.size())) {
        return;
    }
    const auto& options = m_tabs[m_activeTab].options;
    if (optIndex < 0 || optIndex >= static_cast<int>(options.size())) {
        return;
    }

    bool nextState = !toggle->isToggled();
    Mod::get()->setSavedValue<bool>(options[optIndex].id, nextState);
}

void PauseModMenu::onShowInfo(CCObject* sender) {
    int idx = sender->getTag();
    if (idx < 0 || idx >= static_cast<int>(m_currentPageInfos.size())) {
        return;
    }
    const auto& [title, text] = m_currentPageInfos[idx];
    FLAlertLayer::create(title.c_str(), text.c_str(), "OK")->show();
}

PauseModMenu* PauseModMenu::create(std::vector<ModTab> tabs) {
    auto ret = new PauseModMenu();
    if (ret && ret->init(std::move(tabs))) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}
