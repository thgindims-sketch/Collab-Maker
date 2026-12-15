#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

// Scrollable list of all collabs with the ability to open or delete each one.
class CollabListLayer : public cocos2d::CCLayer {
protected:
    geode::ScrollLayer* m_scroll = nullptr;

    void refreshList();

    void onOpenCollab(cocos2d::CCObject*);
    void onDeleteCollab(cocos2d::CCObject*);
    void onBack(cocos2d::CCObject*);

    void onEnter() override;
    void keyBackClicked() override;
    bool init() override;

public:
    static CollabListLayer* create();
};