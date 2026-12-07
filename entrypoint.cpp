#include <cstdio>
#include <Windows.h>
#include <ManiaModLoader.h>
#include <SonicMania.h>

// Loader entry point. This bootstrap intentionally does not patch game logic yet.
extern "C" __declspec(dllexport) ModInfo ManiaModInfo = { ModLoaderVer, GameVer };

extern "C" __declspec(dllexport) void LinkGameLogic()
{
    OutputDebugStringA("[AdventureCoop] DLL loaded; co-op hook is not implemented yet.\n");
}