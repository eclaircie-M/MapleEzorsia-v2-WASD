# MapleEzorsia-v2-WASD

A fork of **444Ro666/MapleEzorsia-v2** adding native **WASD character movement** for GMS v83 clients.

## What's Added

* **Native WASD Movement**: Hooks `CInputSystem::IsKeyPressed` (`0x0059a25a`) to map `W/A/S/D` to `Up/Left/Down/Right` while keeping arrow keys working.
* **No Chat Conflict**: Typing in chat or login boxes works normally without moving your character.
* **Packed Client Support**: As same as MapleEzorsia v2
* **Config Toggle**: Controlled via `config.ini`.

## Usage

1. Download `dinput8.dll` and `config.ini` from **Releases** and place them in your v83 game folder.
2. Configure `config.ini`:
   ```ini
   [controls]
   enableWASD=1
   ```
3. *(Optional)* Rebind default in-game hotkeys on `W` (World Map), `A` (Ability), `S` (Skill), and `D` (Quest) in Key Config (`\`).

## Build

Open `Ezorsia V2.sln` in Visual Studio 2022 and build **`Release | x86`**.

## Credits

* Upstream framework by **444Ro666** (`MapleEzorsia-v2`)
* **Microsoft Detours**
* **Google Gemini**
