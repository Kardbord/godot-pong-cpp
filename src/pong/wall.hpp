#ifndef PONG_WALL_HPP
#define PONG_WALL_HPP

#include <godot_cpp/classes/static_body2d.hpp>
#include <godot_cpp/classes/wrapped.hpp>

namespace pong {

  class Wall: public godot::StaticBody2D {
    GDCLASS(Wall, godot::StaticBody2D)

  protected:
    static auto _bind_methods() -> void;
  };

} // namespace pong

#endif // PONG_WALL_HPP
