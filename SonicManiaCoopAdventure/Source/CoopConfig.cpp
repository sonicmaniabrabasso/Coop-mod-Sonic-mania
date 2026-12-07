#include "CoopConfig.hpp"
#include <Windows.h>
#include <cwchar>
#include <iterator>
namespace Coop {
static float ReadFloat(const wchar_t* section,const wchar_t* key,float fallback,const wchar_t* iniPath) {
 wchar_t buffer[64]{}, fallbackText[64]{};
 swprintf_s(fallbackText,L"%g",fallback);
 GetPrivateProfileStringW(section,key,fallbackText,buffer,static_cast<DWORD>(std::size(buffer)),iniPath);
 wchar_t* end=nullptr; const float value=std::wcstof(buffer,&end);
 return end==buffer ? fallback : value;
}
void LoadConfig(const wchar_t* iniPath) {
 g_config.enabled=GetPrivateProfileIntW(L"Coop",L"Enabled",1,iniPath)!=0;
 g_config.layout=GetPrivateProfileIntW(L"Coop",L"Layout",0,iniPath)==0 ? Layout::Horizontal : Layout::Vertical;
 g_config.divider=ReadFloat(L"Coop",L"Divider",0.5f,iniPath);
 g_config.independentCameras=GetPrivateProfileIntW(L"Coop",L"IndependentCameras",1,iniPath)!=0;
 g_config.allowPlayersToSeparate=GetPrivateProfileIntW(L"Coop",L"AllowSeparation",1,iniPath)!=0;
 g_config.player1Controller=static_cast<std::uint32_t>(GetPrivateProfileIntW(L"Input",L"Player1",0,iniPath));
 g_config.player2Controller=static_cast<std::uint32_t>(GetPrivateProfileIntW(L"Input",L"Player2",1,iniPath));
}
}
