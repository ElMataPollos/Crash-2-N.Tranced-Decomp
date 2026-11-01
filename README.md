# Crash Bandicoot 2: N-Tranced (GBA) - Matching Decompilation

[![Progress](https://img.shields.io/badge/Progress-57.83%25-brightgreen.svg)](#project-status)
[![Decompiled Functions](https://img.shields.io/badge/Functions-1%2C452%20%2F%202%2C511-blue.svg)](#project-status)
[![Platform](https://img.shields.io/badge/Platform-Game%20Boy%20Advance-orange.svg)](#target-rom)
[![Language](https://img.shields.io/badge/Language-C99%20%2F%20C%2B%2B98-lightgrey.svg)](#repository-structure)

A work-in-progress matching decompilation of **Crash Bandicoot 2: N-Tranced** for the Game Boy Advance (GBA).

The objective of this project is to reconstruct the original C source code to yield a byte-equivalent binary matching the retail European ROM (`baserom.gba`). This serves as an archival preservation effort and creates a robust foundation for future enhancements and native PC source ports.

---

## Target ROM

This project targets the retail European release:

* **Title:** Crash Bandicoot 2 - N-Tranced
* **Region:** Europe (`AGB-AC8P-EUR`) (English, French, German, Spanish, Italian, Dutch)
* **Release Date:** March 2003
* **Size:** 8,388,608 bytes (8 MB)
* **CRC32:** `0F1D06A0`
* **SHA-1:** `ee9234ca15ba2caa71fad7d6af71e27b2030ae0b`

> [!NOTE]
> This repository does **NOT** distribute copyrighted game ROMs, proprietary binaries, or ripped audio/visual assets. Users must provide their own legally obtained copy of the ROM.

---

## Project Status

```text
Total Modules Implemented:  172
Total Decompiled Functions: 1,452 / 2,511
Progress Bar:               [#################-------------] 57.83%
```

### Decompiled Subsystems Overview

| Subsystem | Coverage | Key Components |
| :--- | :---: | :--- |
| **Engine Core & Syscalls** | 100% | BIOS wrappers, Heap allocator, IRQ/VBlank handling, Keypad/D-Pad input, PRNG. |
| **Math & Utilities** | 100% | Fixed-point math (Q24.8 & Q8.8), Bresenham line tracers, Time/String formatters. |
| **Graphics Engine** | 100% | OAM manager, Palette cache & cycling, VRAM DMA queues, Sprite bank loader, Affine BG2. |
| **Actor & Entity Hierarchy** | 100% | Base entities, Collidable list, Ground/Moving sprites, Part lists, Directional probes. |
| **Crate Physics & Mechanics** | 100% | Regular/Bounce/Nitro/TNT crates, Checkpoints, Switches, Time Trial crates, Break logic. |
| **Pickups & Interactive Props** | 100% | Wumpa fruits, Extra life masks, Stopwatches, Colored/Clear Gems, Floating platforms. |
| **Player Controller & Physics** | 100% | Ground movement, Jump/Spin/Slide/Body slam, Swim controller (freestyle, drift, stroke). |
| **Cutscenes & Dialogs** | 100% | Slideshow player, Cutscene sequencer, Power dialog popups. |
| **Menu Systems & UI** | 100% | In-game HUD, Pause menu (pages, widgets, collectibles), Save slot management. |
| **Terrain & Level Systems** | 100% | Collision terrain probing (slopes, solid tiles), Tile cache cells, Room transitions, Progress tracker. |
| **Enemies Subsystem** | 100% | 26 enemy types, Patrol paths, Homing vectors, Periodic spawners, Knocked physics. |
| **Boss Encounters** | 100% | Tiny Tiger (hop physics & leaves), Dingodile (shield, rockets, sharks), Neo Cortex (crosshairs & gems), Hovercraft (3D affine suite). |

---

## Repository Structure

```text
Crash-Bandicoot-2-N-Tranced-Decomp/
├── include/            # C headers and GBA hardware registers
│   ├── gba/            # Hardware I/O defines and register memory maps
│   ├── engine/         # System, display, text, and math subsystems
│   ├── game/           # Gameplay structures (crash, crates, enemies, bosses, ui)
│   └── constants/      # Game entity and animation constants
├── src/                # Fully decompiled C source code
│   ├── engine/         # Engine runtime and hardware drivers
│   └── game/           # Gameplay logic, physics, controllers, and boss battles
└── tools/              # Project tools and verification scripts
    ├── progress.py     # Decompilation progress calculator
    └── progress.jsonl  # Append-only module verification ledger
```

---

## Verification & Tracking

To verify module integrity and calculate current progress:

```bash
# Using standard Python:
python tools/progress.py

# Or using uv:
uv run python tools/progress.py
```

The script scans all registered modules, verifies their existence on disk, and prints the function count and global percentage.

---

## Acknowledgements

* **Vicarious Visions** for developing the original GBA titles.
* The **Crash Bandicoot XS decompilation team** ([CrashBandicootXS-decomp](https://github.com/Almamu/CrashBandicootXS-decomp)) for their ground-breaking reverse-engineering work on the earlier engine revision.
* The broader **GBA Decompilation Community** for tools, documentation, and reverse-engineering resources.

---

## Legal & Disclaimer

This project is a clean-room reverse engineering effort conducted strictly for educational, research, and digital preservation purposes.

* *Crash Bandicoot* and *Crash Bandicoot 2: N-Tranced* are registered trademarks of **Activision Publishing, Inc.** / **Microsoft Corporation**.
* Game Boy Advance is a registered trademark of **Nintendo Co., Ltd.**
* This repository does not claim ownership of any original code, audio, or visual assets. All trademarks belong to their respective owners.
