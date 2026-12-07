# Sonic Mania Adventure Split-Screen

Experimental Steam / Mania Mod Loader project.

## Goal

Reuse Sonic Mania's existing player entities and camera system to add local split-screen to Adventure (Mania) Mode, without switching the game into Competition Mode or importing its race rules.

## Verified initialization paths

The public Sonic Mania decompilation (RSDKModding/Sonic-Mania-Decompilation, Player.c) has three useful reference points:

- Player_StageLoad() chooses Player_LoadSpritesVS() only when globals->gameMode == MODE_COMPETITION; otherwise it calls Player_LoadSprites().
- Player_LoadSprites() initializes the normal player and optional sidekick, with the normal single-player camera setup.
- Player_LoadSpritesVS() loops over the Competition Session's player count, copies the existing spawn entity into player slots, assigns the selected character to each slot, and creates a camera for each player.

Sonic Mania Addendum (KiaraGale/Sonic-Mania-Addendum, Player.c) provides a more direct co-op reference:

- Its Player_StageLoad() keeps globals->gameMode == MODE_MANIA and selects the co-op path only when its own co-op options enable more than one player.
- Before loading co-op players, it sets VIDEOSETTING_SCREENCOUNT to the configured player count.
- Player_LoadSpritesCoop() copies the existing spawn entity into player slots 0–3, assigns the selected character and controller ID, calls Camera_SetTargetEntity(p, player), and adds a camera for each player.
- The Addendum routine also relies on Addendum-specific globals, options, player-count data, and other changes elsewhere in that project. It cannot simply be copied into the stock Steam game.

This confirms the intended architecture: keep Adventure/Mania mode active, but use a co-op player/camera initialization path. It also confirms that we should reuse the engine's player slots instead of inventing new player objects.

## Important Steam mod-loader constraint

Codes.lst is the loader's memory-code/patch format (for example, write8, write16, writenop, and conditional code blocks). It does not compile or execute a new C function such as Player_LoadSpritesCoop().

For Steam code mods, the documented mod format uses DLLFile= to load a ManiaAPI code DLL. Therefore, a data-only mod.ini plus Codes.lst is not sufficient for implementing the custom initialization logic described above. A DLL may be avoidable only if the entire feature can be expressed safely as verified static patches, which has not been established and is unlikely for the full co-op setup.

## Current status

- mod.ini: present, currently declares Codes=Codes.lst.
- Codes.lst: present as an intentionally empty baseline; no guessed addresses.
- Co-op runtime implementation: not implemented.
- Steam executable version / address map: not verified.
- DLL / build artifact: none.
- In-game test: not performed.

## Next technical steps

1. Identify the exact Steam game executable version and Mania Mod Loader / ManiaAPI target.
2. Inspect the Competition player initialization and camera code in the matching Steam build.
3. Build a small ManiaAPI DLL that hooks the correct Adventure initialization point and adapts the Addendum-style player/camera setup without changing the game mode.
4. Add the correct DLLFile= entry only once the DLL exists and is built for the matching API.
5. Test incrementally: two-player initialization, independent controls, camera split layout, respawn/death, transitions, and then more players if supported.

No placeholder addresses or pretend build artifacts are included.
