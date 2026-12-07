# Engine integration work remaining
1. Renderer adapter: intercept scene rendering and render once per player viewport, restoring viewport/scissor state.
2. Player adapter: use the game's native P2 path without sharing mutable state.
3. Input adapter: route each controller to its character.
4. Camera adapter: set the active camera before each scene render.
5. UI adapter: per-viewport HUD or shared overlay.
6. Lifecycle: title, zones, bosses, death, respawn, cutscenes.
Resolve symbols and signatures against the exact supported executable and SDK. Do not guess raw addresses.
