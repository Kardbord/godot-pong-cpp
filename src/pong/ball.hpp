#ifndef PONG_BALL_HPP
#define PONG_BALL_HPP

#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/classes/wrapped.hpp>
#include <godot_cpp/variant/vector2.hpp>
#include <pong/side.hpp>

namespace pong {

  class Ball: public godot::CharacterBody2D {
    GDCLASS(Ball, godot::CharacterBody2D)

  public:
    auto set_speed(double const speed) -> void;
    auto get_speed() const -> double;

    auto serve(godot::Vector2 const &spawn_pos, Side const to_side) -> void;

    auto _physics_process(double const delta) -> void override;

  protected:
    static auto _bind_methods() -> void;

  private:
    double m_speed{400.0};
  };

} // namespace pong

#endif // PONG_BALL_HPP
