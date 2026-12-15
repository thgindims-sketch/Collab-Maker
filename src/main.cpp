// Collab Maker — Geode mod entry point.
//
// This file is the top-level starting point of the mod. All real logic lives in
// dedicated, self-contained modules under src/:
//
//   Models/  - the shared data model (CollabPart, CollabData) and its JSON
//              serialization
//   Utils/   - helpers, e.g. persistent storage for the collab list
//   Layers/  - full-screen UI layers (collab list + collab detail), one folder
//              per layer
//   Popups/  - small dialog popups (new collab + part editor), one folder per
//              popup
//   Hooks/   - GameObject modifications; one file per hooked class; here we
//              hook LevelBrowserLayer to expose the collab buttons
//   main.cpp - this file: mod bootstrap
//
// Nothing needs to be done here — the $modify hooks in Hooks/ register
// themselves automatically when the mod loads, and CMake compiles every
// *.cpp found under src/, so new modules are picked up without any changes.

#include <Geode/DefaultInclude.hpp>
using namespace geode::prelude;