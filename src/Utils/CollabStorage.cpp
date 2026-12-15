#include "CollabStorage.hpp"

namespace CollabStorage {

std::vector<CollabData> load() {
    if (!Mod::get()->hasSavedValue("collabs_v2")) {
        // One-time migration from the old "collabs" (list of names) format.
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

void save(std::vector<CollabData> const& list) {
    Mod::get()->setSavedValue("collabs_v2", list);
}

}