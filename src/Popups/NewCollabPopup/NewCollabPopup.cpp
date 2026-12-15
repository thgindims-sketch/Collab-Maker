#include "NewCollabPopup.hpp"

#include <Geode/ui/Notification.hpp>

#include "../../Utils/CollabStorage.hpp"

using namespace geode::prelude;

bool NewCollabPopup::init(std::string const& text) {
    if (!Popup::init(320.f, 160.f)) {
        return false;
    }
    this->setTitle("New Collab");

    m_nameInput = TextInput::create(250.f, text, "bigFont.fnt");
    m_mainLayer->addChildAtPosition(m_nameInput, Anchor::Center, { 0.f, 10.f });

    auto makeBtn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Let's Get To Work!"),
        this,
        menu_selector(NewCollabPopup::onMakeCollab)
    );
    makeBtn->setScale(0.85f);
    m_buttonMenu->addChildAtPosition(makeBtn, Anchor::Bottom, { 0.f, 25.f });
    return true;
}

void NewCollabPopup::onMakeCollab(CCObject*) {
    std::string collabName = m_nameInput ? m_nameInput->getString() : "";
    if (collabName.empty()) return;

    auto collabs = CollabStorage::load();
    CollabData newCollab;
    newCollab.name = collabName;
    collabs.push_back(newCollab);
    CollabStorage::save(collabs);

    Notification::create("Collab Added!", NotificationIcon::Success)->show();
    this->onClose(nullptr);
}

NewCollabPopup* NewCollabPopup::create(std::string const& text) {
    auto ret = new NewCollabPopup();
    if (ret->init(text)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}