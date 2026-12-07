# Engine findings: Adventure split-screen bridge

This note records source-level facts from the public Sonic Mania decompilation and Addendum. It is not a claim that the mod already works in-game.

## 1. Stock Mania initialization

In `SonicMania/Objects/Global/Player.c`, `Player_StageLoad()` does:

```cpp
if (globals->gameMode == MODE_COMPETITION)
    Player_LoadSpritesVS();
else
    Player_LoadSprites();
```

Therefore Mania Mode never enters the native VS player initialization path in an unmodified game.

## 2. What the native VS path already does

Stock `Player_LoadSpritesVS()`:

1. Obtains `EntityCompetitionSession *session = CompetitionSession_GetSession()`.
2. Finds the existing stage Player spawn entity.
3. Iterates `session->playerCount` player slots.
4. Copies the spawn entity into each native Player slot.
5. Assigns the selected character using `GET_CHARACTER_ID(1 + i)`.
6. Assigns controller `i + 1`.
7. Assigns the native camera with `Camera_SetTargetEntity(i, player)`.
8. Removes the original spawn entity after initialization.

This is the engine behavior the mod should reuse. We should not implement another player-slot system or custom camera renderer.

## 3. Why a direct call is not yet safe

`CompetitionSession_GetSession()` returns the session pointer stored in `globals->competitionSession`. The VS initializer reads `session->playerCount` immediately. That session is prepared by the Competition flow; the source does not establish that it is initialized for a Mania stage.

The Competition screen count is also configured by surrounding Competition flow. It is not set inside `Player_LoadSpritesVS()` itself.

So a hook that merely changes the branch condition or calls `Player_LoadSpritesVS()` in Mania could read invalid/unprepared session data or leave the screen layout at one view.

## 4. Addendum reference

Addendum adds `Player_LoadSpritesCoop()` and selects it only when its own co-op options are active while `globals->gameMode == MODE_MANIA`. Its routine reuses native player slots, assigns controller IDs, targets cameras through `Camera_SetTargetEntity()`, and adds cameras. Its `Player_StageLoad()` also calls the native video-setting API for screen count.

This proves the desired architecture is feasible in a Mania-mode stage, but Addendum's extra player configuration, save data, options, and structure changes are not part of stock Mania or the current ManiaAPI header. They are reference behavior, not drop-in code.

## 5. Next implementation boundary

The mod needs a version-matched runtime hook around the stock Player stage-load decision, plus a stock-game-safe source for the player count and character selection. The bridge must:

- Leave `globals->gameMode` as `MODE_MANIA` for the entire stage.
- Reuse the existing spawn entity and native Player slots.
- Reuse the engine's controller IDs and camera-targeting functions.
- Set the native screen count for the requested player count.
- Avoid relying on an uninitialized Competition session.
- Preserve the normal single-player path when co-op is disabled.

No hard-coded hook address should be added until the exact Steam executable build and hook bytes are verified.