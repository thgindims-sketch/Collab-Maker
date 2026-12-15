#pragma once

#include "../Models/CollabData.hpp"

using namespace geode::prelude;

// Persistent storage abstraction for the collab list.
// Handles loading, saving and one-time migration from the legacy format.
namespace CollabStorage {

// Loads all saved collabs, migrating the legacy "collabs" format on first use.
std::vector<CollabData> load();

// Persists the full list of collabs to the mod's saved values.
void save(std::vector<CollabData> const& list);

}