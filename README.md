# Sonic Mania Adventure Split-Screen

Experimental code mod for the Steam version of Sonic Mania.

## Goal

Add local split-screen to Adventure / Mania Mode by adapting the game's existing Competition-mode player and camera initialization. The mod must keep Mania Mode active: it must not turn the stage into a Competition match, and it must not create a second player, camera, input, or rendering system.

## Verified engine behavior

The public [Sonic Mania decompilation](https://github.com/RSDKModding/Sonic-Mania-Decompilation) confirms:

- `Player_StageLoad()` calls `Player_LoadSpritesVS()` only when `globals->gameMode == MODE_COMPETITION`; every other mode uses `Player_LoadSprites()`.
- `Player_LoadSpritesVS()` reuses the stage's existing Player spawn entity, copies it into native player slots, assigns each player's character and controller ID, and calls `Camera_SetTargetEntity()` for each player.
- `Player_LoadSpritesVS()` reads `session->playerCount` from `CompetitionSession_GetSession()`. That session is part of Competition's setup, so simply redirecting Mania to this function without preparing its required session data is unsafe.
- The native VS initialization routine itself does not set the screen count. Competition's surrounding flow configures that separately.
- [Sonic Mania Addendum](https://github.com/KiaraGale/Sonic-Mania-Addendum) keeps Mania Mode active and demonstrates a Mania-specific initialization path that reuses the engine's player slots, controller IDs, camera targeting, and native screen-count setting. Its additional data structures and offsets are Addendum-specific and cannot be copied into stock Mania as-is.

See [ENGINE_FINDINGS.md](ENGINE_FINDINGS.md) for the source-level findings and the next implementation boundary.

## Current build

- Visual Studio Win32 DLL project: configured.
- ManiaAPI and Mania Mod Loader headers: fetched by CI.
- GitHub Actions Windows build: successful on 2026-12-07.
- Artifact: `SonicManiaAdventureCoop` (contains `mod.ini` and `SonicManiaAdventureCoop.dll`).
- Loader entry point: present and exports `ManiaModInfo` and `LinkGameLogic()`.

A successful CI build only proves that the bootstrap DLL compiles. It does **not** mean the co-op feature is playable yet.

## Implementation status

- [x] Mod Loader recognizes the mod package.
- [x] Win32 bootstrap DLL builds in CI.
- [x] Native Competition initialization path identified.
- [ ] Safe Mania-mode bridge into the native multi-camera initialization.
- [ ] Two independent controllers in Adventure Mode.
- [ ] In-game tests: stage entry, respawn, death, pause, and act transitions.

## Compatibility constraint

The uploaded Steam executable must be matched to the target build before installing a runtime hook. The current ManiaAPI header does not expose a ready-made `Player_StageLoad()` hook, and no verified hook address or byte signature has been established yet. Do not guess an address or temporarily switch the whole game to Competition mode; either could crash or change Adventure behavior.

## Mod files

- `mod.ini` loads `SonicManiaAdventureCoop.dll`.
- `entrypoint.cpp` currently provides the Mania Mod Loader bootstrap only.
- `dllmain.cpp` contains the Windows DLL entry point.
- `.github/workflows/build.yml` builds and packages the Win32 DLL.