#include "CollabListLayer.hpp"

#include <Geode/ui/Notification.hpp>

#include "../../Utils/CollabStorage.hpp"
#include "../CollabDetailLayer/CollabDetailLayer.hpp"

using namespace geode::prelude;

void CollabListLayer::refreshList() {
    if (!m_scroll) return;
    m_scroll->m_contentLayer->removeAllChildren();

    auto collabs = CollabStorage::load();
    float itemHeight = 42.f;
    float gap = 4.f;
    float totalHeight = std::max(220.f, collabs.size() * (itemHeight + gap) + gap);
    m_scroll->m_contentLayer->setContentSize({ 356.f, totalHeight });

    for (size_t i = 0; i < collabs.size(); ++i) {
        auto cell = CCNode::create();
        cell->setContentSize({ 348.f, itemHeight });
        cell->setAnchorPoint({ 0.f, 0.f });
        cell->setPosition({ 4.f, totalHeight - (i + 1) * (itemHeight + gap) });

        auto bg = CCScale9Sprite::create("square02b_001.png");
        bg->setContentSize({ 348.f, itemHeight });
        bg->setColor(i % 2 == 0 ? ccc3(145, 78, 38) : ccc3(175, 100, 52));
        bg->setPosition({ 174.f, itemHeight / 2 });
        cell->addChild(bg);

        auto label = CCLabelBMFont::create(collabs[i].name.c_str(), "bigFont.fnt");
        label->limitLabelWidth(200.f, 0.55f, 0.1f);
        label->setAnchorPoint({ 0.f, 0.5f });
        label->setPosition({ 12.f, itemHeight / 2 });
        cell->addChild(label);

        auto itemMenu = CCMenu::create();
        itemMenu->setPosition({ 0.f, 0.f });
        cell->addChild(itemMenu);

        auto openSpr = ButtonSprite::create("Edit", "goldFont.fnt", "GJ_button_01.png", 0.7f);
        openSpr->setScale(0.75f);
        auto openBtn = CCMenuItemSpriteExtra::create(
            openSpr,
            this,
            menu_selector(CollabListLayer::onOpenCollab)
        );
        openBtn->setTag(static_cast<int>(i));
        openBtn->setPosition({ 274.f, itemHeight / 2 });
        itemMenu->addChild(openBtn);

        auto delSpr = CCSprite::createWithSpriteFrameName("GJ_trashBtn_001.png");
        delSpr->setScale(0.65f);
        auto delBtn = CCMenuItemSpriteExtra::create(
            delSpr,
            this,
            menu_selector(CollabListLayer::onDeleteCollab)
        );
        delBtn->setTag(static_cast<int>(i));
        delBtn->setPosition({ 328.f, itemHeight / 2 });
        itemMenu->addChild(delBtn);

        m_scroll->m_contentLayer->addChild(cell);
    }

    m_scroll->moveToTop();
}

void CollabListLayer::onEnter() {
    CCLayer::onEnter();
    this->refreshList();
}

bool CollabListLayer::init() {
    if (!CCLayer::init()) return false;

    auto winSize = CCDirector::sharedDirector()->getWinSize();
    this->setKeypadEnabled(true);
    this->addChild(geode::createLayerBG(), -1);

    auto listLayer = GJListLayer::create(
        nullptr,
        "My Collabs",
        { 191, 114, 62, 255 },
        356.f,
        220.f,
        0
    );
    listLayer->setPosition(winSize / 2 - listLayer->getContentSize() / 2);
    this->addChild(listLayer, 2);

    m_scroll = geode::ScrollLayer::create({ 356.f, 220.f });
    m_scroll->m_contentLayer->setLayout(nullptr);
    m_scroll->ignoreAnchorPointForPosition(false);
    m_scroll->setAnchorPoint({ 0.5f, 0.5f });
    m_scroll->setPosition(winSize / 2);
    this->addChild(m_scroll, 3);

    auto backMenu = cocos2d::CCMenu::create();
    backMenu->setPosition({ 0.f, 0.f });
    this->addChild(backMenu, 5);

    auto backBtn = CCMenuItemSpriteExtra::create(
        cocos2d::CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"),
        this,
        menu_selector(CollabListLayer::onBack)
    );
    backBtn->setPosition({ 25.f, winSize.height - 25.f });
    backMenu->addChild(backBtn);

    this->refreshList();
    return true;
}

void CollabListLayer::onOpenCollab(cocos2d::CCObject* sender) {
    int idx = sender->getTag();
    auto collabs = CollabStorage::load();
    if (idx >= 0 && idx < static_cast<int>(collabs.size())) {
        geode::pushSceneWithLayer(CollabDetailLayer::create(idx));
    }
}

void CollabListLayer::onDeleteCollab(cocos2d::CCObject* sender) {
    int idx = sender->getTag();
    auto collabs = CollabStorage::load();
    if (idx >= 0 && idx < static_cast<int>(collabs.size())) {
        collabs.erase(collabs.begin() + idx);
        CollabStorage::save(collabs);
        Notification::create("Collab Deleted", NotificationIcon::Info)->show();
        this->refreshList();
    }
}

void CollabListLayer::onBack(cocos2d::CCObject*) {
    cocos2d::CCDirector::sharedDirector()->popSceneWithTransition(0.5f, PopTransition::kPopTransitionFade);
}

void CollabListLayer::keyBackClicked() {
    this->onBack(nullptr);
}

CollabListLayer* CollabListLayer::create() {
    auto ret = new CollabListLayer();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}