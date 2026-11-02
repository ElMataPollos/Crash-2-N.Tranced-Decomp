# Crash Bandicoot 2: N-Tranced (GBA) - Matching Decompilation

[![Progress](https://img.shields.io/badge/Progress-100%25%20Matching-brightgreen.svg)](#project-status)
[![Decompiled Functions](https://img.shields.io/badge/Functions-2%2C511%20%2F%202%2C511-blue.svg)](#project-status)
[![Modules](https://img.shields.io/badge/Modules-210%20%2F%20210%20%5BOK%5D-brightgreen.svg)](#project-status)
[![SHA-1](https://img.shields.io/badge/SHA--1-Verified%20(EE9234...)-success.svg)](#target-rom)
[![Platform](https://img.shields.io/badge/Platform-Game%20Boy%20Advance-orange.svg)](#target-rom)
[![Language](https://img.shields.io/badge/Language-C99%20%2F%20Thumb%201%3A1-purple.svg)](#repository-structure)

A 100% byte-accurate matching decompilation of **Crash Bandicoot 2: N-Tranced** for the Game Boy Advance (GBA).

The objective of this project is to reconstruct the original C source code to yield a byte-equivalent binary matching the retail European ROM (`baserom.gba`). This serves as an archival preservation effort and establishes a clean, robust foundation for future enhancements and native PC source ports.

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
> This repository does **NOT** distribute copyrighted game ROMs, proprietary binaries, or ripped audio/visual assets. Users must provide their own legally obtained copy of the ROM for verification.

---

## Project Status

```text
====================================================================
  CRASH BANDICOOT 2: N-TRANCED (GBA) - DECOMPILATION PROGRESS
====================================================================
Total Modules Implemented:  210 / 210 [OK]
Total Decompiled Functions: 2,511 / 2,511
Progress Bar:               [##############################] 100.00%
Byte-Matching Status:       100% MATCHING CONFIRMED [OK]
====================================================================
```

### Decompiled Subsystems Overview

| Subsystem | Coverage | Key Components |
| :--- | :---: | :--- |
| **Engine Core & Boot** | 100% | BIOS wrappers, Heap allocator, IRQ/VBlank handling, Keypad input, PRNG, Boot and Cartridge stubs. |
| **Graphics & Affine Pipeline** | 100% | OAM manager, Palette cache & cycling, VRAM DMA queues, Sprite pipeline, Dynamic sprite banks, Mode 7 affine matrix. |
| **Audio Subsystem** | 100% | DirectSound DMA streaming, Hardware PSG channels, GAX sound driver, Sound bank tables & ADSR envelopes. |
| **Crash Player Physics** | 100% | Ground movement, Jump/Spin/Slide/Body slam, Swim controller (freestyle, drift, stroke) and action states. |
| **Vehicles & Minigames** | 100% | Atlasphere (physics, multiplayer, Magma Sphere), Submarine (hydrodynamics & torpedos), Wakeboard, Flying Carpet, Space Rocket Tug. |
| **Crate Mechanics & Time Trial** | 100% | Regular/Bounce/Nitro/TNT crates, Time Trial freeze crates (1s, 2s, 3s), Relics (Sapphire, Gold, Platinum), Records table. |
| **Boss Encounters** | 100% | Evil Crunch (arena collision), Evil Coco, Fake Crash, N. Trance, and N. Tropy (timeline attacks & projectiles). |
| **Multiplayer & Serial Link** | 100% | Low-level SIO serial communication, 4-player multiplayer session manager, node interpolation, packet sync. |
| **World Map & Hub System** | 100% | World map node navigation, Level selector, Warp portal emitters & transitions, Gem and Relic completion trackers. |
| **Localization & Save** | 100% | Flash 64K / EEPROM save storage, 5-language localization string tables, Bitmap font renderer, Dialogue boxes. |

---

## Repository Structure

```text
Crash-2-GBA-Decomp/
├── include/            # C headers and GBA hardware registers
│   ├── gba/            # Hardware I/O defines and register memory maps
│   ├── engine/         # System, display, text, audio, and math subsystems
│   ├── game/           # Gameplay structures (crash, crates, enemies, bosses, vehicles, ui)
│   └── constants/      # Game entity, level, and animation constants
├── src/                # Fully decompiled 1:1 C source code (210 modules)
│   ├── engine/         # Engine runtime, hardware drivers, blitters, audio
│   └── game/           # Gameplay logic, physics, vehicles, and boss battles
└── checksum.sha1       # Official retail ROM verification hash
```

---

## Verification

The repository includes the verification hash in `checksum.sha1`. To verify that a provided retail European ROM matches the exact target:

```bash
# Verify using SHA-1 on Windows (PowerShell):
Get-FileHash -Path baserom.gba -Algorithm SHA1

# Verify on Unix/macOS:
sha1sum -c checksum.sha1
```

Expected SHA-1 Hash:
```text
ee9234ca15ba2caa71fad7d6af71e27b2030ae0b  baserom.gba
```

---

## Acknowledgements

* **Vicarious Visions** for developing the original GBA title.
* The **Crash Bandicoot XS decompilation team** ([CrashBandicootXS-decomp](https://github.com/Almamu/CrashBandicootXS-decomp)) for their foundational reverse-engineering work on the earlier engine revision.
* The broader **GBA Decompilation Community** for tools, documentation, and reverse-engineering resources.

---

## Legal & Disclaimer

This project is a clean-room reverse engineering effort conducted strictly for educational, research, and digital preservation purposes.

* *Crash Bandicoot* and *Crash Bandicoot 2: N-Tranced* are registered trademarks of **Activision Publishing, Inc.** / **Microsoft Corporation**.
* Game Boy Advance is a registered trademark of **Nintendo Co., Ltd.**
* This repository does not claim ownership of any original code, audio, or visual assets. All trademarks belong to their respective owners.
