#ifndef PONG_PADDLE_HPP
#define PONG_PADDLE_HPP

#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/classes/wrapped.hpp>
#include <godot_cpp/variant/string_name.hpp>
namespace pong {

  class Paddle: public godot::CharacterBody2D {
    GDCLASS(Paddle, godot::CharacterBody2D)

  public:
    auto set_speed(double const speed) -> void;
    auto get_speed() const -> double;

    auto set_up_action(godot::StringName const &up_action) -> void;
    auto get_up_action() const -> godot::StringName;

    auto set_down_action(godot::StringName const &down_action) -> void;
    auto get_down_action() const -> godot::StringName;

    auto _physics_process(double const delta) -> void override;

  protected:
    static auto _bind_methods() -> void;

  private:
    double m_speed{400.0};
    godot::StringName m_up_action{"move_up"};
    godot::StringName m_down_action{"move_down"};
  };

} // namespace pong

#endif // PONG_PADDLE_HPP
