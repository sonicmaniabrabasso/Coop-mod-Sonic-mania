#include <Windows.h>
#include <ManiaModLoader.h>
#include <SonicMania.h>

using namespace SonicMania;

// This is a diagnostic overlay, not the final split-screen renderer.
// It draws a visible centre divider while a stage is running so we can
// confirm that LinkGameLogic, object registration and stage callbacks work.

static Object CoopTestObject{};

static void CoopTestDraw()
{
    // 424x240 is the standard Sonic Mania logical screen size.
    // ScreenRelative=true keeps the marker fixed to the screen.
    DrawLine(212, 0, 212, 240, 0x00FF00, 255, Ink_None, TRUE);
    DrawLine(0, 120, 424, 120, 0x00A5FF, 255, Ink_None, TRUE);
}

static void CoopTestSetup(void*)
{
    Entity* entity = reinterpret_cast<Entity*>(EntityInfo.CurrentEntity);
    if (!entity)
        return;

    entity->Visible = TRUE;
    entity->Priority = ACTIVE_ALWAYS;
    entity->DrawOrder = 14;
    entity->UpdateRange.X = 0x7FFF0000;
    entity->UpdateRange.Y = 0x7FFF0000;
}

static void CoopTestStageLoad()
{
    // Spawn one screen-space diagnostic object for the current stage.
    if (CoopTestObject.ObjectID < 0x400)
        SpawnObject(static_cast<short>(CoopTestObject.ObjectID), 0, 0, 0);
}

extern "C" __declspec(dllexport) ModInfo ManiaModInfo = { ModLoaderVer, GameVer };

extern "C" __declspec(dllexport) void LinkGameLogic()
{
    OutputDebugStringA("[Co-op Adventure] LinkGameLogic reached. Registering diagnostic overlay.\\n");

    CreateObject(
        CreateSlot_New,
        &CoopTestObject,
        "CoopSplitScreenTest",
        sizeof(Entity),
        sizeof(Object),
        nullptr,
        nullptr,
        nullptr,
        CoopTestDraw,
        CoopTestSetup,
        CoopTestStageLoad,
        nullptr,
        nullptr,
        nullptr
    );
}
