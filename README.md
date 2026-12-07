<p align="center">
  <img src="docs/images/banner.png" alt="XMD Recompiled" />
</p>

<p align="center">
  <strong>X-Men: Destiny (Xbox 360), statically recompiled to run natively on PC.</strong>
</p>

<p align="center">
  <a href="https://github.com/florinp93/xmd-recompiled/releases">
    <img src="https://img.shields.io/github/v/release/florinp93/xmd-recompiled?include_prereleases&style=for-the-badge&label=Latest%20release&color=B3261E" alt="Latest release" />
  </a>
  <a href="https://ko-fi.com/zerkiller">
    <img src="https://img.shields.io/badge/Ko--Fi-Buy%20me%20a%20coffee-FF5E5B?style=for-the-badge&logo=ko-fi&logoColor=white" alt="Ko-fi" />
  </a>
  <a href="https://github.com/florinp93">
    <img src="https://img.shields.io/badge/Other-Projects-0AB4F5?style=for-the-badge&logo=github&logoColor=white" alt="Other Projects" />
  </a>
</p>

---

XMD Recompiled is a PC port of **X-Men: Destiny** built with the
[ReXGlue SDK](https://github.com/rexglue/rexglue-sdk). The game's Xbox 360
PowerPC executable is translated ahead of time into portable C++ and compiled
into a native program. There is no emulator and no JIT at runtime.

> **You need your own copy of the game.** XMD Recompiled contains no game
> files. The installer asks for an Xbox 360 ISO of X-Men: Destiny that you
> dumped yourself.

## ✨ Features

- Playable through the story, including the Ferry Building fight with Quicksilver
- 30, 60 or 120 FPS with the game running at its normal speed
- Render resolution scale up to 4x and anisotropic filtering up to 16x
- Mouse & keyboard, plus SDL controllers (Xbox, DualSense, DualShock, generic)
- FPS counter on F3

## 🎮 Getting started

1. Download `xmd_installer.exe` from the
   [latest release](https://github.com/florinp93/xmd-recompiled/releases).
2. Run it and point it at your X-Men: Destiny ISO. It extracts the game next
   to the port and creates a desktop shortcut.
3. Start the game from the launcher.

## ⚙️ Settings

The launcher writes `xmd.toml` next to `xmd.exe`; the game reads it on start.

| Setting | Launcher | `xmd.toml` |
|---|---|---|
| Resolution scale (1x to 4x) | Graphics | `resolution_scale` |
| Frame rate cap (30 / 60 / 120) | Graphics | `video_mode_refresh_rate` (twice the frame rate) |
| Anisotropic filtering (off to 16x) | Graphics | `anisotropic_override` (0 = off, 1 to 5 = 1x to 16x) |
| Fullscreen | Graphics | `fullscreen` |
| Output dithering | Graphics | `present_dither` |
| Keyboard & mouse | Input | `mnk_mode` |
| Mouse camera and sensitivity | Input | `mnk_mouse`, `mnk_sensitivity` |
| Log level | Advanced | `log_level` |
| FPS counter | F3 in game | |
| FPS log once per second | | `xmd_log_fps = true` |

The game presents a frame every second vblank, so `video_mode_refresh_rate = 240`
gives 120 FPS.

## 🛠️ Building from source

### Requirements

- Windows 10/11 x64
- Clang 18+, CMake 3.25+, Ninja
- Visual Studio 2022 (Windows SDK)
- [Inno Setup 6](https://jrsoftware.org/isdl.php) for the installer

### Steps

```powershell
.\setup.ps1
```

`setup.ps1` clones the ReXGlue SDK `v0.10.0` into `thirdparty\rexglue-sdk` and
applies `patches\sdk\rexglue-sdk-v0.10.0.patch`.

Extract your ISO into `game\` so the entrypoint is at `game\default.xex`, then
build the port:

```powershell
cmake --preset win-amd64-release -DREXSDK_DIR=thirdparty\rexglue-sdk
cmake --build out\build\win-amd64-release
```

The build runs `rexglue codegen` on the first build and whenever the manifest
or XEX changes.

To build the game, launcher, `extract-xiso` and the installer in one go:

```powershell
.\build_release.ps1
```

Output: `installer_output\xmd_installer.exe`.

### Layout

```
.
├── CMakeLists.txt / CMakePresets.json
├── xmd_manifest.toml          ReXGlue project manifest
├── generated/rexglue.cmake    SDK boilerplate (codegen output is gitignored)
├── src/                       App and hooks on the recompiled game
├── launcher/                  Settings launcher (Win32 + ImGui + DX11)
├── installer/                 Inno Setup script and default config
├── patches/sdk/               Patches applied to the ReXGlue SDK
├── tools/extract-xiso/        ISO extractor bundled with the installer
├── docs/                      Notes
├── game/                      Your extracted game files (gitignored)
└── thirdparty/rexglue-sdk/    ReXGlue SDK (cloned by setup, gitignored)
```

## 📚 Documentation

| Document | Topic |
|---|---|
| [ReXGlue notes](docs/rexglue_notes.md) | SDK workflow and command reference |

## 🤖 AI Usage Disclosure

Transparency and integrity are important to this project. Artificial Intelligence (AI) tools were utilized as part of the development and maintenance workflow, strictly serving as an assistant to handle repetitive, time-consuming, and low-level tasks. 

### How AI Was Used:
* **Documentation:** Generating initial drafts, organizing notes, and structuring documentation to keep project progress up to date.
* **Research & Exploration:** Investigating APIs, syntax references, and conceptual troubleshooting.
* **Git Workflows:** Assisting with routine commit descriptions, repository maintenance tasks, and boilerplate structuring.

### Human Oversight:
While AI accelerated the auxiliary workflow, all core architectural decisions, advanced problem-solving, code implementation, and final reviews were entirely human-driven. The AI served to eliminate friction, allowing focus on high-level logic and feature development.

## Credits

- [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk), which makes the
  recompilation possible
- [extract-xiso](https://github.com/XboxDev/extract-xiso) for ISO extraction
- Everyone who has tested and reported bugs

## Legal

XMD Recompiled is an unofficial fan project and is not affiliated with or
endorsed by Activision, Silicon Knights, Marvel or Microsoft. *X-Men: Destiny*
is a trademark of its respective owners. This repository contains no game code
or assets; you must provide your own legally obtained copy of the game.
