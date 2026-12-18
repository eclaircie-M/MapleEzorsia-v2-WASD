# MapleEzorsia-v2-WASD

A fork of **444Ro666/MapleEzorsia-v2** adding native **WASD character movement** for GMS v83 clients.

## What's Added

* **Native WASD Movement**: Hooks `CInputSystem::IsKeyPressed` (`0x0059a25a`) to map `W/A/S/D` to `Up/Left/Down/Right` while keeping arrow keys working.
* **Portal / Ladder Interactions**: Hooks `CUserLocal::OnKey` (`0x0094c856`). When WASD is enabled, an incoming `'W'` key event is rewritten to `VK_UP` (`0x26`, with the `DIK_UP` `0xC8` scan code patched into `lParam`) right before the original call, natively routing into `CUserLocal::TryEnterPortal` (`0x0094df9b`) for portal entry, ladder climbing, and rope grabbing.
* **No Chat Conflict**: Typing in chat or login boxes works normally — chat input goes through the Windows message queue (`WM_CHAR`), while `CUserLocal::OnKey` only receives field character key events when no UI edit box holds focus, so the two paths are naturally isolated.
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

## Disclaimer

This project is provided strictly for educational, interoperability, and accessibility research purposes (adding optional WASD key-mapping ergonomics). It does **not** contain, distribute, or bundle any copyrighted game binaries, assets, or proprietary data files, nor does it provide gameplay cheats or automation.

MapleStory and all related trademarks and assets are the property of Nexon Korea Corporation / Nexon America Inc. This independent open-source project is not affiliated with, endorsed by, or sponsored by Nexon. Use at your own discretion and in accordance with applicable laws and server terms.
