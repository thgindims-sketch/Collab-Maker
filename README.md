# Collab Maker

**Collab Maker** is an in-game project management and organization mod for **Geometry Dash**, built using the [Geode SDK](https://geode-sdk.org). It allows collab hosts and creators to plan, track, and manage every detail of their collaborative levels directly inside the game.

---

## Purpose & Why You Need It

Organizing a Geometry Dash collab usually requires juggling multiple external tools—Discord threads, Google Sheets, Notepad files, and in-game notes—just to remember who has which part, which trigger groups are free, and what the song offset is. Switching between windows constantly breaks your workflow while building.

**The goal of Collab Maker** is to bring all essential collab management tools straight into Geometry Dash. Whether you are hosting a large megacollab or coordinating a simple two-player layout, the mod keeps all your project data organized, persistent, and accessible in a single click without ever leaving the game.

---

## Key Features

### 1. Multi-Collab Management
- **Create & Store Projects:** Spin up new collab workspaces directly from the level browser menu (`LevelBrowserLayer`) and switch between them anytime.
- **Persistent Local Storage:** All collabs, settings, and part rosters are automatically saved locally using Geode's JSON serialization (`matjson`), ensuring your data stays safe across game restarts.

### 2. Project Overview & Metadata
Each collab features a dedicated editing screen where you can configure global project settings:
- **Collab Name & Host:** Keep track of the working title and the host's nickname.
- **Song Name / ID:** Store the Newgrounds song ID or custom song title for quick reference.
- **Song Start Offset:** Save the exact starting timestamp/offset of the track so every builder stays synced.
- **Automatic Progress Tracking:** A live progress indicator calculates overall completion percentage based on finished parts (`Done / Total`).

### 3. Granular Part Tracker
Break your level down into individual sections and assign details to every creator:
- **Builder & Percentage Range:** Assign a creator's nickname and decorator nickname, like "NicknameGP/NicknameDECO" and  their exact percentage interval (e.g., `0–15%`, `45–60%`).
- **Group Allocations (`GP Groups` & `Deco`):** Prevent group ID conflicts by explicitly tracking which group ranges belong to gameplay and which belong to decoration for every part.
- **Dual Part Offsets (`Offset 1` & `Offset 2`):** Record multiple song offsets per part—ideal for split parts, drops, or multi-section assignments.
- **Visual Status & Replacement Flags:**
  - Mark parts as **Finished** (highlighted in green).
  - Toggle the **Replaced** flag (highlighted in red) when a creator drops out or gets swapped, keeping your roster history accurate.
### 4. Quality-of-Life & Export Tools
- **One-Click Clipboard Summary:** Generate a clean, formatted text breakdown of the entire collab (metadata + full part list with groups, offsets, and statuses) and copy it straight to your clipboard to paste into Discord announcements or level descriptions.
- **Host Verdict Generator:** A built-in randomizer button for fun host feedback and creative prompts when you're stuck.

---

## How to Use

1. Open any level browser screen in Geometry Dash.
2. Click the **Edit Icon** in the bottom menu to open the **New Collab** popup, enter a project name, and click **Let's Get To Work!**.
3. Click the **Menu Icon** next to it to open **My Collabs**, where all your projects are listed.
4. Click **Edit** on any collab to configure its song, offset, host, and add or modify individual parts using the **+ Part** button.
5. Use **Copy Summary** at the bottom of the collab page whenever you want to share the current roster with your team.

---

## License

This project is open-source and distributed under the [MIT License](LICENSE).

