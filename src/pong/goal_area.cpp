#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/classes/global_constants.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/object.hpp>
#include <godot_cpp/core/property_info.hpp>
#include <pong/ball.hpp>
#include <pong/goal_area.hpp>

namespace pong {

  auto GoalArea::_bind_methods() -> void {
    using ::godot::ClassDB;
    using ::godot::D_METHOD;
    using ::godot::MethodInfo;
    using ::godot::PROPERTY_HINT_ENUM;
    using ::godot::PropertyInfo;
    using ::godot::Variant;

    ClassDB::bind_method(D_METHOD("get_side"), &GoalArea::get_side);
    ClassDB::bind_method(D_METHOD("set_side", "side"), &GoalArea::set_side);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "side", PROPERTY_HINT_ENUM, "Left,Right"), "set_side", "get_side");
    BIND_ENUM_CONSTANT(PONG_SIDE_LEFT);
    BIND_ENUM_CONSTANT(PONG_SIDE_RIGHT);

    ADD_SIGNAL(MethodInfo("goal_scored", PropertyInfo(Variant::INT, "side")));

    ClassDB::bind_method(D_METHOD("on_body_entered", "body"), &GoalArea::on_body_entered);
  }

  auto GoalArea::set_side(Side const side) -> void { m_side = side; }
  auto GoalArea::get_side() const -> Side { return m_side; }

  auto GoalArea::_ready() -> void {
    using ::godot::Callable;
    this->connect("body_entered", Callable(this, "on_body_entered"));
  }

  auto GoalArea::on_body_entered(godot::Node2D *body) -> void {
    using ::godot::CharacterBody2D;
    using ::godot::Object;

    if (Object::cast_to<Ball>(body) == nullptr) {
      return;
    }
    emit_signal("goal_scored", m_side);
  }

} // namespace pong
