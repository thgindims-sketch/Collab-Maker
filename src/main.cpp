#include <Geode/Geode.hpp>

#include <Geode/modify/LevelBrowserLayer.hpp>

#include <Geode/ui/Popup.hpp>

#include <Geode/ui/TextInput.hpp>

#include <Geode/ui/Notification.hpp>



using namespace geode::prelude;



struct CollabPart {

    std::string builder = "Unknown";

    std::string gpGroup = "1-10";

    std::string decoGroup = "11-20";

    std::string percent = "0-10%";

    std::string offset = "0.00s";

    std::string offset2 = "0.00s";

    bool replaced = false;

    bool done = false;

};



struct CollabData {

    std::string name;

    std::string song = "Not set";

    std::string offset = "0.00s";

    std::string host = "Me";

    std::vector<CollabPart> parts;

};



template <>

struct matjson::Serialize<CollabPart> {

    static Result<CollabPart> fromJson(matjson::Value const& val) {

        CollabPart p;

        p.builder = val["builder"].asString().unwrapOr("Unknown");

        p.gpGroup = val["gpGroup"].asString().unwrapOr("1-10");

        p.decoGroup = val["decoGroup"].asString().unwrapOr("11-20");

        p.percent = val["percent"].asString().unwrapOr("0-10%");

        p.offset = val["offset"].asString().unwrapOr("0.00s");

        p.offset2 = val["offset2"].asString().unwrapOr("0.00s");

        p.replaced = val["replaced"].asBool().unwrapOr(false);

        p.done = val["done"].asBool().unwrapOr(false);

        return Ok(p);

    }



    static matjson::Value toJson(CollabPart const& p) {

        return matjson::makeObject({

            { "builder", p.builder },

            { "gpGroup", p.gpGroup },

            { "decoGroup", p.decoGroup },

            { "percent", p.percent },

            { "offset", p.offset },

            { "offset2", p.offset2 },

            { "replaced", p.replaced },

            { "done", p.done }

        });

    }

};



template <>

struct matjson::Serialize<CollabData> {

    static Result<CollabData> fromJson(matjson::Value const& val) {

        CollabData c;

        c.name = val["name"].asString().unwrapOr("Unnamed");

        c.song = val["song"].asString().unwrapOr("Not set");

        c.offset = val["offset"].asString().unwrapOr("0.00s");

        c.host = val["host"].asString().unwrapOr("Me");

        c.parts = val["parts"].as<std::vector<CollabPart>>().unwrapOr(std::vector<CollabPart>{});

        return Ok(c);

    }



    static matjson::Value toJson(CollabData const& c) {

        return matjson::makeObject({

            { "name", c.name },

            { "song", c.song },

            { "offset", c.offset },

            { "host", c.host },

            { "parts", c.parts }

        });

    }

};



static std::vector<CollabData> loadCollabs() {

    if (!Mod::get()->hasSavedValue("collabs_v2")) {

        std::vector<CollabData> migrated;

        auto oldList = Mod::get()->getSavedValue<std::vector<std::string>>("collabs");

        for (auto const& name : oldList) {

            CollabData c;

            c.name = name;

            migrated.push_back(c);

        }

        Mod::get()->setSavedValue("collabs_v2", migrated);

        Mod::get()->setSavedValue("collabs", std::vector<std::string>{});

        return migrated;

    }

    return Mod::get()->getSavedValue<std::vector<CollabData>>("collabs_v2");

}



static void saveCollabs(std::vector<CollabData> const& list) {

    Mod::get()->setSavedValue("collabs_v2", list);

}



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



    bool init(int collabIdx, int partIdx, std::function<void()> onSave) {

        if (!Popup::init(360.f, 265.f)) return false;



        m_collabIdx = collabIdx;

        m_partIdx = partIdx;

        m_onSave = onSave;



        auto collabs = loadCollabs();

        CollabPart part;

        if (m_collabIdx >= 0 && m_collabIdx < static_cast<int>(collabs.size()) &&

            m_partIdx >= 0 && m_partIdx < static_cast<int>(collabs[m_collabIdx].parts.size())) {

            part = collabs[m_collabIdx].parts[m_partIdx];

            this->setTitle("Edit Part");

        } else {

            this->setTitle("Add Part");

        }



        auto winSize = m_mainLayer->getContentSize();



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



    void onSaveClicked(CCObject*) {

        auto collabs = loadCollabs();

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



        saveCollabs(collabs);

        if (m_onSave) m_onSave();

        this->onClose(nullptr);

    }



public:

    static PartEditorPopup* create(int collabIdx, int partIdx, std::function<void()> onSave) {

        auto ret = new PartEditorPopup();

        if (ret->init(collabIdx, partIdx, onSave)) {

            ret->autorelease();

            return ret;

        }

        delete ret;

        return nullptr;

    }

};



class CollabDetailLayer : public cocos2d::CCLayer {

protected:

    int m_collabIdx = 0;

    TextInput* m_nameInput = nullptr;

    TextInput* m_songInput = nullptr;

    TextInput* m_offsetInput = nullptr;

    TextInput* m_hostInput = nullptr;

    CCLabelBMFont* m_progressLabel = nullptr;

    geode::ScrollLayer* m_partsScroll = nullptr;



    void refreshParts() {

        if (!m_partsScroll) return;

        m_partsScroll->m_contentLayer->removeAllChildren();



        auto collabs = loadCollabs();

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



    bool init(int collabIdx) {

        if (!CCLayer::init()) return false;

        m_collabIdx = collabIdx;



        auto collabs = loadCollabs();

        if (m_collabIdx < 0 || m_collabIdx >= static_cast<int>(collabs.size())) return false;

        auto const& data = collabs[m_collabIdx];



        auto winSize = CCDirector::sharedDirector()->getWinSize();

        this->setKeypadEnabled(true);

        this->addChild(geode::createLayerBG(), -1);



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



    void saveHeaderSilent() {

        auto collabs = loadCollabs();

        if (m_collabIdx < 0 || m_collabIdx >= static_cast<int>(collabs.size())) return;

        if (m_nameInput && !m_nameInput->getString().empty()) {

            collabs[m_collabIdx].name = m_nameInput->getString();

        }

        if (m_songInput) collabs[m_collabIdx].song = m_songInput->getString();

        if (m_offsetInput) collabs[m_collabIdx].offset = m_offsetInput->getString();

        if (m_hostInput) collabs[m_collabIdx].host = m_hostInput->getString();

        saveCollabs(collabs);

    }



    void onSaveHeader(CCObject*) {

        this->saveHeaderSilent();

        Notification::create("Collab Saved!", NotificationIcon::Success)->show();

    }



    void onAddPart(CCObject*) {

        this->saveHeaderSilent();

        PartEditorPopup::create(m_collabIdx, -1, [this] {

            this->refreshParts();

        })->show();

    }



    void onEditPart(CCObject* sender) {

        this->saveHeaderSilent();

        PartEditorPopup::create(m_collabIdx, sender->getTag(), [this] {

            this->refreshParts();

        })->show();

    }



    void onToggleReplaced(CCObject* sender) {

        int idx = sender->getTag();

        auto collabs = loadCollabs();

        if (m_collabIdx < 0 || m_collabIdx >= static_cast<int>(collabs.size())) return;

        auto& parts = collabs[m_collabIdx].parts;

        if (idx >= 0 && idx < static_cast<int>(parts.size())) {

            parts[idx].replaced = !parts[idx].replaced;

            saveCollabs(collabs);

            this->refreshParts();

        }

    }



    void onDeletePart(CCObject* sender) {

        int idx = sender->getTag();

        auto collabs = loadCollabs();

        if (m_collabIdx < 0 || m_collabIdx >= static_cast<int>(collabs.size())) return;

        auto& parts = collabs[m_collabIdx].parts;

        if (idx >= 0 && idx < static_cast<int>(parts.size())) {

            parts.erase(parts.begin() + idx);

            saveCollabs(collabs);

            this->refreshParts();

        }

    }



    void onSpinHostWheel(CCObject*) {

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



    void onShowGuide(CCObject*) {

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



    void onCopySummary(CCObject*) {

        this->saveHeaderSilent();

        auto collabs = loadCollabs();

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



    void onBack(cocos2d::CCObject*) {

        this->saveHeaderSilent();

        cocos2d::CCDirector::sharedDirector()->popSceneWithTransition(0.5f, PopTransition::kPopTransitionFade);

    }



    void keyBackClicked() override {

        this->onBack(nullptr);

    }



public:

    static CollabDetailLayer* create(int collabIdx) {

        auto ret = new CollabDetailLayer();

        if (ret->init(collabIdx)) {

            ret->autorelease();

            return ret;

        }

        delete ret;

        return nullptr;

    }

};



class CollabListLayer : public cocos2d::CCLayer {

protected:

    geode::ScrollLayer* m_scroll = nullptr;



    void refreshList() {

        if (!m_scroll) return;

        m_scroll->m_contentLayer->removeAllChildren();

        auto collabs = loadCollabs();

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



    void onEnter() override {

        CCLayer::onEnter();

        this->refreshList();

    }



    bool init() override {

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



    void onOpenCollab(cocos2d::CCObject* sender) {

        int idx = sender->getTag();

        auto collabs = loadCollabs();

        if (idx >= 0 && idx < static_cast<int>(collabs.size())) {

            geode::pushSceneWithLayer(CollabDetailLayer::create(idx));

        }

    }



    void onDeleteCollab(cocos2d::CCObject* sender) {

        int idx = sender->getTag();

        auto collabs = loadCollabs();

        if (idx >= 0 && idx < static_cast<int>(collabs.size())) {

            collabs.erase(collabs.begin() + idx);

            saveCollabs(collabs);

            Notification::create("Collab Deleted", NotificationIcon::Info)->show();

            this->refreshList();

        }

    }



    void onBack(cocos2d::CCObject*) {

        cocos2d::CCDirector::sharedDirector()->popSceneWithTransition(0.5f, PopTransition::kPopTransitionFade);

    }



    void keyBackClicked() override {

        this->onBack(nullptr);

    }



public:

    static CollabListLayer* create() {

        auto ret = new CollabListLayer();

        if (ret->init()) {

            ret->autorelease();

            return ret;

        }

        delete ret;

        return nullptr;

    }

};



class NewCollabPopup : public geode::Popup {

protected:

    TextInput* m_nameInput = nullptr;



    bool init(std::string const& text) {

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



public:

    void onMakeCollab(CCObject*) {

        std::string collabName = m_nameInput ? m_nameInput->getString() : "";

        if (collabName.empty()) return;

        auto collabs = loadCollabs();

        CollabData newCollab;

        newCollab.name = collabName;

        collabs.push_back(newCollab);

        saveCollabs(collabs);

        Notification::create("Collab Added!", NotificationIcon::Success)->show();

        this->onClose(nullptr);

    }



    static NewCollabPopup* create(std::string const& text) {

        auto ret = new NewCollabPopup();

        if (ret->init(text)) {

            ret->autorelease();

            return ret;

        }

        delete ret;

        return nullptr;

    }

};



class $modify(CollabMaker, LevelBrowserLayer) {

    bool init(GJSearchObject* object) {

        if (!LevelBrowserLayer::init(object)) {

            return false;

        }



        auto makerSpr = CCSprite::createWithSpriteFrameName("GJ_editBtn_001.png");

        makerSpr->setScale(0.5f);

        auto collabMakerButton = CCMenuItemSpriteExtra::create(

            makerSpr,

            this,

            menu_selector(CollabMaker::onCollabMakerButton)

        );

        collabMakerButton->setID("collab-maker-button"_spr);



        auto listSpr = CCSprite::createWithSpriteFrameName("GJ_menuBtn_001.png");

        listSpr->setScale(0.65f);

        auto collabListButton = CCMenuItemSpriteExtra::create(

            listSpr,

            this,

            menu_selector(CollabMaker::onCollabListButton)

        );

        collabListButton->setID("collab-list-button"_spr);



        auto menu = this->getChildByID("bottom-menu");

        menu->addChild(collabMakerButton);

        menu->addChild(collabListButton);

        menu->updateLayout();

        return true;

    }



    void onCollabMakerButton(CCObject*) {

        NewCollabPopup::create("Enter collab name")->show();

    }



    void onCollabListButton(CCObject*) {

        geode::pushSceneWithLayer(CollabListLayer::create());

    }

};


