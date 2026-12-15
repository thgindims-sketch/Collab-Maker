#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/TextInput.hpp>

using namespace geode::prelude;

// Full view of a single collab: header info, parts list and management controls.
class CollabDetailLayer : public cocos2d::CCLayer {
protected:
    int m_collabIdx = 0;
    TextInput* m_nameInput = nullptr;
    TextInput* m_songInput = nullptr;
    TextInput* m_offsetInput = nullptr;
    TextInput* m_hostInput = nullptr;
    CCLabelBMFont* m_progressLabel = nullptr;
    geode::ScrollLayer* m_partsScroll = nullptr;

    void refreshParts();
    void saveHeaderSilent();

    void onSaveHeader(CCObject*);
    void onAddPart(CCObject*);
    void onEditPart(CCObject*);
    void onToggleReplaced(CCObject*);
    void onDeletePart(CCObject*);
    void onSpinHostWheel(CCObject*);
    void onShowGuide(CCObject*);
    void onCopySummary(CCObject*);
    void onBack(cocos2d::CCObject*);

    bool init(int collabIdx);
    void keyBackClicked() override;

public:
    static CollabDetailLayer* create(int collabIdx);
};