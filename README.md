# Sonic Mania Adventure Split-Screen

Experimental code mod for the Steam version of Sonic Mania.

## Goal

Add local split-screen to Adventure / Mania Mode by adapting the game's existing Competition-mode player and camera initialization. The mod must keep Mania Mode active: it must not turn the stage into a Competition match, and it must not create duplicate player systems.

## Verified reference behavior

The public [Sonic Mania decompilation](https://github.com/RSDKModding/Sonic-Mania-Decompilation) shows that `Player_StageLoad()` uses a separate initialization path for Competition Mode. Its `Player_LoadSpritesVS()` routine copies the stage's existing spawn entity into the engine's player slots, assigns the selected character to each slot, and creates a camera for each player.

[Sonic Mania Addendum](https://github.com/KiaraGale/Sonic-Mania-Addendum) demonstrates the desired Adventure-mode architecture. It keeps `MODE_MANIA`, selects its co-op initialization path only when multiple players are enabled, sets the screen count, reuses the existing player slots, assigns controller IDs, targets cameras at those players, and adds cameras.

The Addendum routine depends on code and data structures that are not present in the stock Steam game. It is a reference for behavior, not code that can be copied directly into a ManiaAPI DLL.

## Current build

- Visual Studio Win32 DLL project: configured.
- ManiaAPI and Mania Mod Loader headers: fetched by CI.
- GitHub Actions Windows build: **successful** on 2026-12-07.
- Artifact: `SonicManiaAdventureCoop` (contains `mod.ini` and `SonicManiaAdventureCoop.dll`).
- Loader entry point: present and exports `ManiaModInfo` and `LinkGameLogic()`.

## What is not implemented yet

- No hook into the stock game's Adventure player-stage initialization.
- No second independent player in Adventure Mode.
- No second camera or split-screen layout in Adventure Mode.
- No in-game test has been completed.

A successful CI build only proves that the bootstrap DLL compiles. It does **not** mean the co-op feature is playable yet.

## Technical constraints

The current Steam build must be matched before installing a runtime hook. The public ManiaAPI header contains fixed-address function and data definitions for a particular target, but it does not expose the stock game's `Player_StageLoad()` entry point or a ready-made co-op hook. Guessing an address or copying Addendum-only offsets could crash the game.

The next implementation step is to identify the exact `Player_StageLoad()` / camera initialization addresses for the user's Steam executable, then hook that path and adapt the Addendum logic using the stock game's available functions. The test sequence will cover stage entry, two independent controllers, split cameras, respawn, death, and act transitions.

## Mod files

- `mod.ini` loads `SonicManiaAdventureCoop.dll`.
- `entrypoint.cpp` currently provides only the Mania Mod Loader bootstrap.
- `dllmain.cpp` contains the Windows DLL entry point.
- `.github/workflows/build.yml` builds and packages the Win32 DLL.
