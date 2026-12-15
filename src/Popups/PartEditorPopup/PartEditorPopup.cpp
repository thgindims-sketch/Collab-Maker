#include "PartEditorPopup.hpp"

#include <Geode/ui/Notification.hpp>

#include "../../Utils/CollabStorage.hpp"

using namespace geode::prelude;

bool PartEditorPopup::init(int collabIdx, int partIdx, std::function<void()> onSave) {
    if (!Popup::init(360.f, 265.f)) return false;

    m_collabIdx = collabIdx;
    m_partIdx = partIdx;
    m_onSave = onSave;

    auto collabs = CollabStorage::load();
    CollabPart part;
    bool editing = m_collabIdx >= 0 && m_collabIdx < static_cast<int>(collabs.size()) &&
                   m_partIdx >= 0 && m_partIdx < static_cast<int>(collabs[m_collabIdx].parts.size());
    if (editing) {
        part = collabs[m_collabIdx].parts[m_partIdx];
        this->setTitle("Edit Part");
    } else {
        this->setTitle("Add Part");
    }

    auto winSize = m_mainLayer->getContentSize();

    // --- Row 1: Builder ---
    auto lblBuilder = CCLabelBMFont::create("Builder:", "goldFont.fnt");
    lblBuilder->setScale(0.55f);
    lblBuilder->setAnchorPoint({ 0.f, 0.5f });
    lblBuilder->setPosition({ 24.f, winSize.height - 50.f });
    m_mainLayer->addChild(lblBuilder);

    m_builderInput = TextInput::create(190.f, "GP/DECO", "bigFont.fnt");
    m_builderInput->setString(part.builder);
    m_builderInput->setScale(0.85f);
    m_builderInput->setPosition({ 225.f, winSize.height - 50.f });
    m_mainLayer->addChild(m_builderInput);

    // --- Row 2: Percent ---
    auto lblPercent = CCLabelBMFont::create("Percent:", "goldFont.fnt");
    lblPercent->setScale(0.55f);
    lblPercent->setAnchorPoint({ 0.f, 0.5f });
    lblPercent->setPosition({ 24.f, winSize.height - 84.f });
    m_mainLayer->addChild(lblPercent);

    m_percentInput = TextInput::create(190.f, "e.g. 0-15%", "bigFont.fnt");
    m_percentInput->setString(part.percent);
    m_percentInput->setScale(0.85f);
    m_percentInput->setPosition({ 225.f, winSize.height - 84.f });
    m_mainLayer->addChild(m_percentInput);

    // --- Row 3: Offsets 1 and 2 ---
    auto lblOffset = CCLabelBMFont::create("Offset 1:", "goldFont.fnt");
    lblOffset->setScale(0.5f);
    lblOffset->setAnchorPoint({ 0.f, 0.5f });
    lblOffset->setPosition({ 24.f, winSize.height - 118.f });
    m_mainLayer->addChild(lblOffset);

    m_offsetInput = TextInput::create(85.f, "0.00s", "bigFont.fnt");
    m_offsetInput->setString(part.offset);
    m_offsetInput->setScale(0.8f);
    m_offsetInput->setPosition({ 135.f, winSize.height - 118.f });
    m_mainLayer->addChild(m_offsetInput);

    auto lblOffset2 = CCLabelBMFont::create("Offset 2:", "goldFont.fnt");
    lblOffset2->setScale(0.5f);
    lblOffset2->setAnchorPoint({ 0.f, 0.5f });
    lblOffset2->setPosition({ 182.f, winSize.height - 118.f });
    m_mainLayer->addChild(lblOffset2);

    m_offset2Input = TextInput::create(85.f, "0.00s", "bigFont.fnt");
    m_offset2Input->setString(part.offset2);
    m_offset2Input->setScale(0.8f);
    m_offset2Input->setPosition({ 286.f, winSize.height - 118.f });
    m_mainLayer->addChild(m_offset2Input);

    // --- Row 4: GP and Deco groups ---
    auto lblGp = CCLabelBMFont::create("GP Groups:", "goldFont.fnt");
    lblGp->setScale(0.5f);
    lblGp->setAnchorPoint({ 0.f, 0.5f });
    lblGp->setPosition({ 24.f, winSize.height - 152.f });
    m_mainLayer->addChild(lblGp);

    m_gpInput = TextInput::create(85.f, "1-50", "bigFont.fnt");
    m_gpInput->setString(part.gpGroup);
    m_gpInput->setScale(0.8f);
    m_gpInput->setPosition({ 135.f, winSize.height - 152.f });
    m_mainLayer->addChild(m_gpInput);

    auto lblDeco = CCLabelBMFont::create("Deco:", "goldFont.fnt");
    lblDeco->setScale(0.5f);
    lblDeco->setAnchorPoint({ 0.f, 0.5f });
    lblDeco->setPosition({ 188.f, winSize.height - 152.f });
    m_mainLayer->addChild(lblDeco);

    m_decoInput = TextInput::create(85.f, "51-100", "bigFont.fnt");
    m_decoInput->setString(part.decoGroup);
    m_decoInput->setScale(0.8f);
    m_decoInput->setPosition({ 280.f, winSize.height - 152.f });
    m_mainLayer->addChild(m_decoInput);

    // --- Toggles: Replaced / Part Finished ---
    m_replacedToggle = CCMenuItemToggler::createWithStandardSprites(this, nullptr, 0.7f);
    m_replacedToggle->toggle(part.replaced);
    m_replacedToggle->setPosition({ 45.f, 58.f });
    m_buttonMenu->addChild(m_replacedToggle);

    auto lblRep = CCLabelBMFont::create("Replaced", "bigFont.fnt");
    lblRep->setScale(0.45f);
    lblRep->setAnchorPoint({ 0.f, 0.5f });
    lblRep->setPosition({ 64.f, 58.f });
    m_mainLayer->addChild(lblRep);

    m_doneToggle = CCMenuItemToggler::createWithStandardSprites(this, nullptr, 0.7f);
    m_doneToggle->toggle(part.done);
    m_doneToggle->setPosition({ 195.f, 58.f });
    m_buttonMenu->addChild(m_doneToggle);

    auto lblDone = CCLabelBMFont::create("Part Finished", "bigFont.fnt");
    lblDone->setScale(0.45f);
    lblDone->setAnchorPoint({ 0.f, 0.5f });
    lblDone->setPosition({ 214.f, 58.f });
    m_mainLayer->addChild(lblDone);

    // --- Save button ---
    auto saveBtn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Save Part"),
        this,
        menu_selector(PartEditorPopup::onSaveClicked)
    );
    saveBtn->setScale(0.85f);
    saveBtn->setPosition({ winSize.width / 2, 24.f });
    m_buttonMenu->addChild(saveBtn);

    return true;
}

void PartEditorPopup::onSaveClicked(CCObject*) {
    auto collabs = CollabStorage::load();
    if (m_collabIdx < 0 || m_collabIdx >= static_cast<int>(collabs.size())) return;

    CollabPart p;
    p.builder = m_builderInput->getString().empty() ? "Unknown" : m_builderInput->getString();
    p.percent = m_percentInput->getString().empty() ? "0-10%" : m_percentInput->getString();
    p.offset = m_offsetInput->getString().empty() ? "0.00s" : m_offsetInput->getString();
    p.offset2 = m_offset2Input->getString().empty() ? "0.00s" : m_offset2Input->getString();
    p.gpGroup = m_gpInput->getString().empty() ? "-" : m_gpInput->getString();
    p.decoGroup = m_decoInput->getString().empty() ? "-" : m_decoInput->getString();
    p.replaced = m_replacedToggle->isToggled();
    p.done = m_doneToggle->isToggled();

    if (m_partIdx >= 0 && m_partIdx < static_cast<int>(collabs[m_collabIdx].parts.size())) {
        collabs[m_collabIdx].parts[m_partIdx] = p;
    } else {
        collabs[m_collabIdx].parts.push_back(p);
    }

    CollabStorage::save(collabs);
    if (m_onSave) m_onSave();
    this->onClose(nullptr);
}

PartEditorPopup* PartEditorPopup::create(int collabIdx, int partIdx, std::function<void()> onSave) {
    auto ret = new PartEditorPopup();
    if (ret->init(collabIdx, partIdx, onSave)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}