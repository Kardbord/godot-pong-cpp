#include <godot_cpp/classes/global_constants.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/object.hpp>
#include <godot_cpp/core/property_info.hpp>
#include <pong/goal_area.hpp>

namespace pong {
  using namespace ::godot;

  auto GoalArea::_bind_methods() -> void {
    ClassDB::bind_method(D_METHOD("get_side"), &GoalArea::get_side);
    ClassDB::bind_method(D_METHOD("set_side", "side"), &GoalArea::set_side);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "side", PROPERTY_HINT_ENUM, "Left,Right"), "set_side", "get_side");
    BIND_ENUM_CONSTANT(PONG_SIDE_LEFT);
    BIND_ENUM_CONSTANT(PONG_SIDE_RIGHT);
  }

  auto GoalArea::set_side(Side const side) -> void { m_side = side; }
  auto GoalArea::get_side() const -> Side { return m_side; }

} // namespace pong
