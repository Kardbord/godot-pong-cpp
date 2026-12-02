#ifndef PONG_BALL_SPAWN_HPP
#define PONG_BALL_SPAWN_HPP

#include <godot_cpp/classes/marker2d.hpp>
#include <godot_cpp/classes/wrapped.hpp>

namespace pong {

  class BallSpawn: public godot::Marker2D {
    GDCLASS(BallSpawn, Marker2D)

  protected:
    static auto _bind_methods() -> void;
  };

} // namespace pong

#endif // PONG_BALL_SPAWN_HPP
