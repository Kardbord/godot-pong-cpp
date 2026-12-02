#ifndef PONG_BALL_HPP
#define PONG_BALL_HPP

#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/classes/wrapped.hpp>

namespace pong {

  class Ball: public godot::CharacterBody2D {
    GDCLASS(Ball, godot::CharacterBody2D)

  protected:
    static auto _bind_methods() -> void;
  };

} // namespace pong

#endif // PONG_BALL_HPP
