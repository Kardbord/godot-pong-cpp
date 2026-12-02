#ifndef PONG_SIDE_HPP
#define PONG_SIDE_HPP

#include <godot_cpp/core/binder_common.hpp>

namespace pong {
  enum Side {
    PONG_SIDE_LEFT  = 0,
    PONG_SIDE_RIGHT = 1,
  };
} // namespace pong

VARIANT_ENUM_CAST(pong::Side)

#endif // PONG_SIDE_HPP
