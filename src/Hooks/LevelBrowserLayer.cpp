#include <Geode/modify/LevelBrowserLayer.hpp>

#include "../Popups/NewCollabPopup/NewCollabPopup.hpp"
#include "../Layers/CollabListLayer/CollabListLayer.hpp"

using namespace geode::prelude;

// Adds two buttons to the bottom menu of the level browser:
// one to create a new collab, and one to open the list of existing collabs.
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