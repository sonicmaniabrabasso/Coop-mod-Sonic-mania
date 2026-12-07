#pragma once
#include "CameraState.hpp"
#include "InputRouting.hpp"
namespace Coop {
struct PlayerView { CameraState camera{}; Rect viewport{}; bool active=false; };
struct CoopRuntime { PlayerView player1{},player2{}; ControllerAssignment controllers{0,1}; bool splitEnabled=true,secondPlayerSpawned=false; };
inline void ConfigureViewports(CoopRuntime& r,int w,int h,float divider,bool horizontal) { CalculateViewports(w,h,divider,horizontal,r.player1.viewport,r.player2.viewport); }
}
