# Sonic Mania Plus engine findings
Research notes only; not runtime-tested.
The decompilation indicates an existing sidekick/player-2 entity path, a player-controlled P2 input function, and camera targeting through Camera_SetTargetEntity.
This does not prove that arbitrary split-screen rendering is available to a regular Mania Mod Loader DLL. Render callback, viewport/scissor setup, and camera sequencing remain unresolved.
