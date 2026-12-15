#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

// A single part of a collab built by one (or a pair of) builders.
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

// Top level data for a single collab project.
struct CollabData {
    std::string name;
    std::string song = "Not set";
    std::string offset = "0.00s";
    std::string host = "Me";
    std::vector<CollabPart> parts;
};
// JSON (de)serialization so the models can be stored in the mod's saved values.
// Implemented inline (header-only) so any translation unit that works with the
// data directly has the full specialization available.
template <>
struct matjson::Serialize<CollabPart> {
    static inline Result<CollabPart> fromJson(matjson::Value const& val) {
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

    static inline matjson::Value toJson(CollabPart const& p) {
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
    static inline Result<CollabData> fromJson(matjson::Value const& val) {
        CollabData c;
        c.name = val["name"].asString().unwrapOr("Unnamed");
        c.song = val["song"].asString().unwrapOr("Not set");
        c.offset = val["offset"].asString().unwrapOr("0.00s");
        c.host = val["host"].asString().unwrapOr("Me");
        c.parts = val["parts"].as<std::vector<CollabPart>>().unwrapOr(std::vector<CollabPart>{});
        return Ok(c);
    }

    static inline matjson::Value toJson(CollabData const& c) {
        return matjson::makeObject({
            { "name", c.name },
            { "song", c.song },
            { "offset", c.offset },
            { "host", c.host },
            { "parts", c.parts }
        });
    }
};