#pragma once
#include "CoopRuntimeState.hpp"
namespace Coop {
class IGameAdapter {
public:
 virtual ~IGameAdapter()=default;
 virtual bool IsGameReady() const=0;
 virtual bool SpawnSecondCharacter()=0;
 virtual bool ReadPlayerPosition(PlayerSlot,float&,float&) const=0;
 virtual bool ReadWorldBounds(WorldBounds&) const=0;
 virtual void PollController(std::uint32_t,PlayerSlot)=0;
 virtual void BeginPlayerRender(PlayerSlot,const Rect&,const CameraState&)=0;
 virtual void EndPlayerRender(PlayerSlot)=0;
};
inline bool UpdatePlayerCamera(IGameAdapter& game,PlayerSlot slot,PlayerView& view) {
 float x=0,y=0; WorldBounds bounds{};
 if(!game.ReadPlayerPosition(slot,x,y)||!game.ReadWorldBounds(bounds)) return false;
 SetCameraTarget(view.camera,x,y); UpdateCamera(view.camera,bounds); return true;
}
}
