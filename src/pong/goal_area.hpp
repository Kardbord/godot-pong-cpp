#ifndef PONG_GOAL_AREA_HPP
#define PONG_GOAL_AREA_HPP

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/wrapped.hpp>

namespace pong {

  class GoalArea: public godot::Area2D {
    GDCLASS(GoalArea, godot::Area2D)

  protected:
    static auto _bind_methods() -> void;
  };

} // namespace pong

#endif // PONG_GOAL_AREA_HPP
