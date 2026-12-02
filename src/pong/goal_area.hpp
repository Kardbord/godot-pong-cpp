#ifndef PONG_GOAL_AREA_HPP
#define PONG_GOAL_AREA_HPP

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/wrapped.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <pong/side.hpp>

namespace pong {

  class GoalArea: public godot::Area2D {
    GDCLASS(GoalArea, godot::Area2D)

  public:
    auto set_side(Side const side) -> void;
    auto get_side() const -> Side;

    auto _ready() -> void override;

  protected:
    static auto _bind_methods() -> void;

  private:
    auto _on_body_entered(godot::Node2D *body) -> void;

    Side m_side{PONG_SIDE_LEFT};
  };

} // namespace pong

#endif // PONG_GOAL_AREA_HPP
