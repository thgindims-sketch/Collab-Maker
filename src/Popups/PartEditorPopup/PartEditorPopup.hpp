#pragma once

#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>

using namespace geode::prelude;

// Popup used to add a new part or edit an existing one inside a collab.
class PartEditorPopup : public geode::Popup {
protected:
    int m_collabIdx = 0;
    int m_partIdx = -1;
    std::function<void()> m_onSave;

    TextInput* m_builderInput = nullptr;
    TextInput* m_percentInput = nullptr;
    TextInput* m_offsetInput = nullptr;
    TextInput* m_offset2Input = nullptr;
    TextInput* m_gpInput = nullptr;
    TextInput* m_decoInput = nullptr;
    CCMenuItemToggler* m_replacedToggle = nullptr;
    CCMenuItemToggler* m_doneToggle = nullptr;

    bool init(int collabIdx, int partIdx, std::function<void()> onSave);
    void onSaveClicked(CCObject*);

public:
    static PartEditorPopup* create(int collabIdx, int partIdx, std::function<void()> onSave);
};