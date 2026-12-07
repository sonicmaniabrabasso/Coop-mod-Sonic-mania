# Sonic Mania Adventure Split-Screen

Experimental Steam / Mania Mod Loader project.

## Goal

Reuse Sonic Mania's existing player entities and camera system to add local split-screen to Adventure Mode, without switching the game into Competition Mode or importing its race rules.

## Reverse-engineering notes

The public Sonic Mania decompilation exposes two relevant initialization paths:

- `Player_LoadSprites()` is the normal Adventure-style path. It initializes the primary player and optionally a sidekick.
- `Player_LoadSpritesVS()` is the Competition path. It copies the spawn entity into player slots, assigns each selected character, assigns controller IDs, and calls `Camera_SetTargetEntity(i, player)`.
- Sonic Mania Addendum contains `Player_LoadSpritesCoop()`. Its implementation expands the same pattern to four player slots, initializes existing player entities, assigns each controller, sets each camera target, and adds cameras.

The Addendum implementation is a reference for the initialization algorithm, not a drop-in patch: it depends on Addendum-specific options and may target a different game build.

## Current status

- Mania Mod Loader manifest: present (`mod.ini`, TargetVersion 5).
- Codes list: present (`Codes.lst`).
- Runtime patch: **not implemented yet**.
- Steam executable addresses/signatures: **not verified yet**.
- Build artifact: **none**.

No guessed addresses or placeholder executable patches are included. The next step is to identify the exact Steam build and map the original initialization call site and camera setup before writing a patch.

## Compatibility

A `mod.ini` and `Codes.lst` alone do not make split-screen functional; the code patch still has to be implemented and tested against the user's exact game build.
