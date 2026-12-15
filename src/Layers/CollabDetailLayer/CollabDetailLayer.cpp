#include "CollabDetailLayer.hpp"

#include <Geode/ui/Notification.hpp>

#include "../../Utils/CollabStorage.hpp"
#include "../../Popups/PartEditorPopup/PartEditorPopup.hpp"

using namespace geode::prelude;

void CollabDetailLayer::refreshParts() {
    if (!m_partsScroll) return;
    m_partsScroll->m_contentLayer->removeAllChildren();

    auto collabs = CollabStorage::load();
    if (m_collabIdx < 0 || m_collabIdx >= static_cast<int>(collabs.size())) return;
    auto& parts = collabs[m_collabIdx].parts;

    int doneCount = 0;
    for (auto const& p : parts) {
        if (p.done) doneCount++;
    }
    int pct = parts.empty() ? 0 : (doneCount * 100) / static_cast<int>(parts.size());
    if (m_progressLabel) {
        m_progressLabel->setString(fmt::format("Progress: {}% ({}/{})", pct, doneCount, parts.size()).c_str());
    }

    float itemH = 44.f;
    float gap = 4.f;
    float totalH = std::max(145.f, parts.size() * (itemH + gap) + gap);
    m_partsScroll->m_contentLayer->setContentSize({ 380.f, totalH });

    for (size_t i = 0; i < parts.size(); ++i) {
        auto const& p = parts[i];

        auto cell = CCNode::create();
        cell->setContentSize({ 372.f, itemH });
        cell->setAnchorPoint({ 0.f, 0.f });
        cell->setPosition({ 4.f, totalH - (i + 1) * (itemH + gap) });

        // Cell background, colored by replaced / done / normal state.
        auto bg = CCScale9Sprite::create("square02b_001.png");
        bg->setContentSize({ 372.f, itemH });
        if (p.replaced) {
            bg->setColor({ 155, 55, 55 });
        } else if (p.done) {
            bg->setColor({ 55, 135, 65 });
        } else {
            bg->setColor(i % 2 == 0 ? ccc3(50, 75, 130) : ccc3(65, 95, 155));
        }
        bg->setPosition({ 186.f, itemH / 2 });
        cell->addChild(bg);

        std::string topText = fmt::format("{} [{}]{}", p.builder, p.percent, p.replaced ? " (REPLACED)" : "");
        auto nameLbl = CCLabelBMFont::create(topText.c_str(), "bigFont.fnt");
        nameLbl->limitLabelWidth(240.f, 0.45f, 0.1f);
        nameLbl->setAnchorPoint({ 0.f, 0.5f });
        nameLbl->setPosition({ 10.f, 30.f });
        cell->addChild(nameLbl);

        std::string subText = fmt::format("GP: {} | Deco: {} | Off: {} / {}", p.gpGroup, p.decoGroup, p.offset, p.offset2);
        auto grpLbl = CCLabelBMFont::create(subText.c_str(), "goldFont.fnt");
        grpLbl->limitLabelWidth(240.f, 0.42f, 0.1f);
        grpLbl->setAnchorPoint({ 0.f, 0.5f });
        grpLbl->setPosition({ 10.f, 13.f });
        cell->addChild(grpLbl);

        auto menu = CCMenu::create();
        menu->setPosition({ 0.f, 0.f });
        cell->addChild(menu);

        auto repToggle = CCMenuItemToggler::createWithStandardSprites(
            this,
            menu_selector(CollabDetailLayer::onToggleReplaced),
            0.55f
        );
        repToggle->toggle(p.replaced);
        repToggle->setTag(static_cast<int>(i));
        repToggle->setPosition({ 275.f, itemH / 2 });
        menu->addChild(repToggle);

        auto editSpr = CCSprite::createWithSpriteFrameName("GJ_editBtn_001.png");
        editSpr->setScale(0.42f);
        auto editBtn = CCMenuItemSpriteExtra::create(
            editSpr,
            this,
            menu_selector(CollabDetailLayer::onEditPart)
        );
        editBtn->setTag(static_cast<int>(i));
        editBtn->setPosition({ 314.f, itemH / 2 });
        menu->addChild(editBtn);

        auto delSpr = CCSprite::createWithSpriteFrameName("GJ_trashBtn_001.png");
        delSpr->setScale(0.55f);
        auto delBtn = CCMenuItemSpriteExtra::create(
            delSpr,
            this,
            menu_selector(CollabDetailLayer::onDeletePart)
        );
        delBtn->setTag(static_cast<int>(i));
        delBtn->setPosition({ 350.f, itemH / 2 });
        menu->addChild(delBtn);

        m_partsScroll->m_contentLayer->addChild(cell);
    }

    m_partsScroll->moveToTop();
}

bool CollabDetailLayer::init(int collabIdx) {
    if (!CCLayer::init()) return false;
    m_collabIdx = collabIdx;

    auto collabs = CollabStorage::load();
    if (m_collabIdx < 0 || m_collabIdx >= static_cast<int>(collabs.size())) return false;
    auto const& data = collabs[m_collabIdx];

    auto winSize = CCDirector::sharedDirector()->getWinSize();
    this->setKeypadEnabled(true);
    this->addChild(geode::createLayerBG(), -1);

    // --- Top panel with the header inputs ---
    auto topPanel = CCScale9Sprite::create("square02b_001.png");
    topPanel->setContentSize({ 420.f, 92.f });
    topPanel->setColor({ 0, 0, 0 });
    topPanel->setOpacity(95);
    topPanel->setPosition({ winSize.width / 2, winSize.height - 54.f });
    this->addChild(topPanel);

    auto lblName = CCLabelBMFont::create("Collab Name", "goldFont.fnt");
    lblName->setScale(0.38f);
    lblName->setPosition({ winSize.width / 2 - 115.f, winSize.height - 17.f });
    this->addChild(lblName);

    m_nameInput = TextInput::create(170.f, "Collab Name", "bigFont.fnt");
    m_nameInput->setString(data.name);
    m_nameInput->setScale(0.72f);
    m_nameInput->setPosition({ winSize.width / 2 - 115.f, winSize.height - 35.f });
    this->addChild(m_nameInput);

    auto lblSong = CCLabelBMFont::create("Song Name / ID", "goldFont.fnt");
    lblSong->setScale(0.38f);
    lblSong->setPosition({ winSize.width / 2 + 45.f, winSize.height - 17.f });
    this->addChild(lblSong);

    m_songInput = TextInput::create(170.f, "Song Name / ID", "bigFont.fnt");
    m_songInput->setString(data.song);
    m_songInput->setScale(0.72f);
    m_songInput->setPosition({ winSize.width / 2 + 45.f, winSize.height - 35.f });
    this->addChild(m_songInput);

    auto lblOffset = CCLabelBMFont::create("Song start offset", "goldFont.fnt");
    lblOffset->setScale(0.35f);
    lblOffset->setPosition({ winSize.width / 2 - 138.f, winSize.height - 56.f });
    this->addChild(lblOffset);

    m_offsetInput = TextInput::create(110.f, "Song start offset", "bigFont.fnt");
    m_offsetInput->setString(data.offset);
    m_offsetInput->setScale(0.72f);
    m_offsetInput->setPosition({ winSize.width / 2 - 138.f, winSize.height - 74.f });
    this->addChild(m_offsetInput);

    auto lblHost = CCLabelBMFont::create("Host", "goldFont.fnt");
    lblHost->setScale(0.38f);
    lblHost->setPosition({ winSize.width / 2 - 25.f, winSize.height - 56.f });
    this->addChild(lblHost);

    m_hostInput = TextInput::create(135.f, "Host", "bigFont.fnt");
    m_hostInput->setString(data.host);
    m_hostInput->setScale(0.72f);
    m_hostInput->setPosition({ winSize.width / 2 - 25.f, winSize.height - 74.f });
    this->addChild(m_hostInput);

    m_progressLabel = CCLabelBMFont::create("Progress: 0% (0/0)", "goldFont.fnt");
    m_progressLabel->setScale(0.45f);
    m_progressLabel->setPosition({ winSize.width / 2 + 125.f, winSize.height - 86.f });
    this->addChild(m_progressLabel);

    // --- Scrollable parts list ---
    auto listBg = CCScale9Sprite::create("square02b_001.png");
    listBg->setContentSize({ 386.f, 148.f });
    listBg->setColor({ 0, 0, 0 });
    listBg->setOpacity(110);
    listBg->setPosition({ winSize.width / 2, 106.f });
    this->addChild(listBg, 1);

    m_partsScroll = geode::ScrollLayer::create({ 380.f, 142.f });
    m_partsScroll->m_contentLayer->setLayout(nullptr);
    m_partsScroll->ignoreAnchorPointForPosition(false);
    m_partsScroll->setAnchorPoint({ 0.5f, 0.5f });
    m_partsScroll->setPosition({ winSize.width / 2, 106.f });
    this->addChild(m_partsScroll, 2);

    // --- Top-right action buttons ---
    auto menu = CCMenu::create();
    menu->setPosition({ 0.f, 0.f });
    this->addChild(menu, 5);

    auto backBtn = CCMenuItemSpriteExtra::create(
        CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"),
        this,
        menu_selector(CollabDetailLayer::onBack)
    );
    backBtn->setPosition({ 24.f, winSize.height - 24.f });
    menu->addChild(backBtn);

    auto saveInfoSpr = ButtonSprite::create("Save", "goldFont.fnt", "GJ_button_01.png", 0.7f);
    saveInfoSpr->setScale(0.7f);
    auto saveInfoBtn = CCMenuItemSpriteExtra::create(
        saveInfoSpr,
        this,
        menu_selector(CollabDetailLayer::onSaveHeader)
    );
    saveInfoBtn->setPosition({ winSize.width / 2 + 162.f, winSize.height - 35.f });
    menu->addChild(saveInfoBtn);

    auto addPartSpr = ButtonSprite::create("+ Part", "goldFont.fnt", "GJ_button_01.png", 0.7f);
    addPartSpr->setScale(0.7f);
    auto addPartBtn = CCMenuItemSpriteExtra::create(
        addPartSpr,
        this,
        menu_selector(CollabDetailLayer::onAddPart)
    );
    addPartBtn->setPosition({ winSize.width / 2 + 105.f, winSize.height - 64.f });
    menu->addChild(addPartBtn);

    auto wheelSpr = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
    wheelSpr->setScale(0.85f);
    auto wheelBtn = CCMenuItemSpriteExtra::create(
        wheelSpr,
        this,
        menu_selector(CollabDetailLayer::onSpinHostWheel)
    );
    wheelBtn->setPosition({ winSize.width / 2 + 175.f, winSize.height - 64.f });
    menu->addChild(wheelBtn);

    auto guideSpr = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
    guideSpr->setScale(0.95f);
    auto guideBtn = CCMenuItemSpriteExtra::create(
        guideSpr,
        this,
        menu_selector(CollabDetailLayer::onShowGuide)
    );
    guideBtn->setPosition({ 24.f, 24.f });
    menu->addChild(guideBtn);

    auto copySpr = ButtonSprite::create("Copy Summary", "goldFont.fnt", "GJ_button_04.png", 0.6f);
    copySpr->setScale(0.7f);
    auto copyBtn = CCMenuItemSpriteExtra::create(
        copySpr,
        this,
        menu_selector(CollabDetailLayer::onCopySummary)
    );
    copyBtn->setPosition({ winSize.width / 2, 18.f });
    menu->addChild(copyBtn);

    this->refreshParts();
    return true;
}

void CollabDetailLayer::saveHeaderSilent() {
    auto collabs = CollabStorage::load();
    if (m_collabIdx < 0 || m_collabIdx >= static_cast<int>(collabs.size())) return;
    if (m_nameInput && !m_nameInput->getString().empty()) {
        collabs[m_collabIdx].name = m_nameInput->getString();
    }
    if (m_songInput) collabs[m_collabIdx].song = m_songInput->getString();
    if (m_offsetInput) collabs[m_collabIdx].offset = m_offsetInput->getString();
    if (m_hostInput) collabs[m_collabIdx].host = m_hostInput->getString();
    CollabStorage::save(collabs);
}

void CollabDetailLayer::onSaveHeader(CCObject*) {
    this->saveHeaderSilent();
    Notification::create("Collab Saved!", NotificationIcon::Success)->show();
}

void CollabDetailLayer::onAddPart(CCObject*) {
    this->saveHeaderSilent();
    PartEditorPopup::create(m_collabIdx, -1, [this] {
        this->refreshParts();
    })->show();
}

void CollabDetailLayer::onEditPart(CCObject* sender) {
    this->saveHeaderSilent();
    PartEditorPopup::create(m_collabIdx, sender->getTag(), [this] {
        this->refreshParts();
    })->show();
}

void CollabDetailLayer::onToggleReplaced(CCObject* sender) {
    int idx = sender->getTag();
    auto collabs = CollabStorage::load();
    if (m_collabIdx < 0 || m_collabIdx >= static_cast<int>(collabs.size())) return;
    auto& parts = collabs[m_collabIdx].parts;
    if (idx >= 0 && idx < static_cast<int>(parts.size())) {
        parts[idx].replaced = !parts[idx].replaced;
        CollabStorage::save(collabs);
        this->refreshParts();
    }
}

void CollabDetailLayer::onDeletePart(CCObject* sender) {
    int idx = sender->getTag();
    auto collabs = CollabStorage::load();
    if (m_collabIdx < 0 || m_collabIdx >= static_cast<int>(collabs.size())) return;
    auto& parts = collabs[m_collabIdx].parts;
    if (idx >= 0 && idx < static_cast<int>(parts.size())) {
        parts.erase(parts.begin() + idx);
        CollabStorage::save(collabs);
        this->refreshParts();
    }
}

void CollabDetailLayer::onSpinHostWheel(CCObject*) {
    static std::vector<std::string> verdicts = {
        "Host says: Buff the wave!",
        "Host says: Needs more glow!",
        "Host says: Deadline is tomorrow!",
        "Host says: 10/10 rate worthy!",
        "Host says: Nerf that blind jump!",
        "Host says: Add camera shake!"
    };
    int r = std::rand() % verdicts.size();
    Notification::create(verdicts[r], NotificationIcon::Info)->show();
}

void CollabDetailLayer::onShowGuide(CCObject*) {
    FLAlertLayer::create(
        nullptr,
        "Collab Edit Guide",
        "<cy>Top Panel:</c> Edit Collab Name, Song Name/ID, Song Start Offset, and Host. Click <cg>Save</c> to apply changes.\n"
        "<cy>+ Part:</c> Add a new part. Write builder nicknames as <cg>GP/DECO</c> (e.g. Player1/Player2).\n"
        "<cy>Part Controls:</c> Toggle <cr>Replaced</c> checkbox, click <cl>Edit</c> to change groups/offsets, or <cr>Trash</c> to delete.\n"
        "<cy>Copy Summary:</c> Copies the full collab roster to clipboard.",
        "OK",
        nullptr,
        380.f
    )->show();
}

void CollabDetailLayer::onCopySummary(CCObject*) {
    this->saveHeaderSilent();

    auto collabs = CollabStorage::load();
    if (m_collabIdx < 0 || m_collabIdx >= static_cast<int>(collabs.size())) return;
    auto const& c = collabs[m_collabIdx];

    std::string out = fmt::format("Collab: {} | Host: {} | Song: {} | Song start offset: {}\n", c.name, c.host, c.song, c.offset);
    for (size_t i = 0; i < c.parts.size(); ++i) {
        auto const& p = c.parts[i];
        out += fmt::format("{}. {} ({}) - Offset 1: {}, Offset 2: {} | GP: {}, Deco: {} [{}]\n",
            i + 1, p.builder, p.percent, p.offset, p.offset2, p.gpGroup, p.decoGroup,
            p.replaced ? "REPLACED" : (p.done ? "DONE" : "WIP")
        );
    }
    clipboard::write(out);
    Notification::create("Copied to Clipboard!", NotificationIcon::Success)->show();
}

void CollabDetailLayer::onBack(cocos2d::CCObject*) {
    this->saveHeaderSilent();
    cocos2d::CCDirector::sharedDirector()->popSceneWithTransition(0.5f, PopTransition::kPopTransitionFade);
}

void CollabDetailLayer::keyBackClicked() {
    this->onBack(nullptr);
}

CollabDetailLayer* CollabDetailLayer::create(int collabIdx) {
    auto ret = new CollabDetailLayer();
    if (ret->init(collabIdx)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}