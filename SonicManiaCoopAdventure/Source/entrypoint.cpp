#include <Windows.h>
#include <ManiaModLoader.h>
#include <SonicMania.h>

extern "C" __declspec(dllexport) ModInfo ManiaModInfo = { ModLoaderVer, GameVer };

extern "C" __declspec(dllexport) void LinkGameLogic()
{
    OutputDebugStringA("[Co-op Adventure] ManiaAPI entry point loaded.\n");
}
