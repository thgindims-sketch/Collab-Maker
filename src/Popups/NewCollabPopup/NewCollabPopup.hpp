#pragma once

#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>

using namespace geode::prelude;

// Simple popup that asks for a name when creating a brand new collab.
class NewCollabPopup : public geode::Popup {
protected:
    TextInput* m_nameInput = nullptr;

    bool init(std::string const& text);

public:
    void onMakeCollab(CCObject*);
    static NewCollabPopup* create(std::string const& text);
};