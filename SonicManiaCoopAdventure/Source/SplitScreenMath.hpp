#pragma once
#include <algorithm>
namespace Coop {
struct Rect { int x,y,width,height; };
inline void CalculateViewports(int screenWidth,int screenHeight,float divider,bool horizontal,Rect& player1,Rect& player2) {
 divider=std::clamp(divider,0.25f,0.75f);
 if(horizontal) { const int splitY=static_cast<int>(screenHeight*divider); player1={0,0,screenWidth,splitY}; player2={0,splitY,screenWidth,screenHeight-splitY}; }
 else { const int splitX=static_cast<int>(screenWidth*divider); player1={0,0,splitX,screenHeight}; player2={splitX,0,screenWidth-splitX,screenHeight}; }
}
}
