#pragma once
#include "SplitScreenMath.hpp"
#include <algorithm>
namespace Coop {
struct CameraState { float x=0,y=0,targetX=0,targetY=0,smoothing=0.18f,deadZoneX=48,deadZoneY=28,viewWidth=424,viewHeight=240; };
struct WorldBounds { float left=0,top=0,right=0,bottom=0; };
inline void SetCameraTarget(CameraState& c,float px,float py) {
 float dx=px-c.x,dy=py-c.y;
 c.targetX=dx>c.deadZoneX ? px-c.deadZoneX : dx < -c.deadZoneX ? px+c.deadZoneX : c.x;
 c.targetY=dy>c.deadZoneY ? py-c.deadZoneY : dy < -c.deadZoneY ? py+c.deadZoneY : c.y;
}
inline void UpdateCamera(CameraState& c,const WorldBounds& b) {
 c.x+=(c.targetX-c.x)*c.smoothing; c.y+=(c.targetY-c.y)*c.smoothing;
 float maxX=std::max(b.left,b.right-c.viewWidth),maxY=std::max(b.top,b.bottom-c.viewHeight);
 c.x=std::clamp(c.x,b.left,maxX); c.y=std::clamp(c.y,b.top,maxY);
}
inline void SnapCamera(CameraState& c,float px,float py,const WorldBounds& b) {
 c.targetX=c.x=px-c.viewWidth*0.5f; c.targetY=c.y=py-c.viewHeight*0.5f; UpdateCamera(c,b);
}
}
