#pragma once
#include <cstdint>
namespace Coop {
enum class Layout : std::uint8_t { Horizontal = 0, Vertical = 1 };
struct Config {
 bool enabled = true;
 Layout layout = Layout::Horizontal;
 float divider = 0.5f;
 bool independentCameras = true;
 bool allowPlayersToSeparate = true;
 std::uint32_t player1Controller = 0;
 std::uint32_t player2Controller = 1;
};
inline Config g_config{};
}
