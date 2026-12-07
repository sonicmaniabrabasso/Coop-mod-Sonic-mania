#pragma once
#include <cstdint>
namespace Coop {
enum class PlayerSlot : std::uint8_t { Player1=0, Player2=1 };
struct ControllerAssignment { std::uint32_t player1=0,player2=1; };
inline std::uint32_t ControllerFor(const ControllerAssignment& a,PlayerSlot p) { return p==PlayerSlot::Player1 ? a.player1 : a.player2; }
inline bool HasDistinctControllers(const ControllerAssignment& a) { return a.player1!=a.player2; }
}
