#include <godot_cpp/classes/global_constants.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/object.hpp>
#include <godot_cpp/core/property_info.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/variant/vector2.hpp>
#include <pong/ball.hpp>

namespace pong {
  auto Ball::_bind_methods() -> void {
    using ::godot::ClassDB;
    using ::godot::D_METHOD;
    using ::godot::PROPERTY_HINT_RANGE;
    using ::godot::PropertyInfo;
    using ::godot::Variant;
    ClassDB::bind_method(D_METHOD("get_speed"), &Ball::get_speed);
    ClassDB::bind_method(D_METHOD("set_speed", "speed"), &Ball::set_speed);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "speed", PROPERTY_HINT_RANGE, "10.0,1000.0,10.0"), "set_speed", "get_speed");
  }

  auto Ball::set_speed(double const speed) -> void { m_speed = speed; }

  auto Ball::get_speed() const -> double { return m_speed; }

  auto Ball::serve(godot::Vector2 const &spawn_pos, Side const to_side) -> void {
    using ::godot::UtilityFunctions;
    using ::godot::Vector2;
    set_position(spawn_pos);
    set_velocity(Vector2(to_side == PONG_SIDE_RIGHT ? get_speed() : -get_speed(), UtilityFunctions::randf_range(-150.0, 150.0)));
  }

  auto Ball::_physics_process(double const delta) -> void {
    auto collision = move_and_collide(get_velocity() * delta);
    if (collision.is_valid()) {
      set_velocity(get_velocity().bounce(collision->get_normal()));
    }
  }

} // namespace pong
