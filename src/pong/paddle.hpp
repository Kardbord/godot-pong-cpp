#ifndef PONG_PADDLE_HPP
#define PONG_PADDLE_HPP

#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/classes/wrapped.hpp>
namespace pong {

  class Paddle: public godot::CharacterBody2D {
    GDCLASS(Paddle, godot::CharacterBody2D)

  protected:
    static auto _bind_methods() -> void;
  };

} // namespace pong

#endif // PONG_PADDLE_HPP
