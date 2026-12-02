#include <godot_cpp/classes/global_constants.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/object.hpp>
#include <godot_cpp/core/property_info.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/variant/vector2.hpp>
#include <pong/ball.hpp>

namespace pong {

  auto Ball::_bind_methods() -> void {
    using namespace godot;
    ::godot::ClassDB::bind_method(godot::D_METHOD("get_speed"), &Ball::get_speed);
    ::godot::ClassDB::bind_method(godot::D_METHOD("set_speed", "speed"), &Ball::set_speed);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "speed", PROPERTY_HINT_RANGE, "0,20,0.01"), "set_speed", "get_speed");
  }

  auto Ball::set_speed(double const speed) -> void { m_speed = speed; }

  auto Ball::get_speed() const -> double { return m_speed; }

  auto Ball::serve(godot::Vector2 const &spawn_pos, bool to_right) -> void {
    set_position(spawn_pos);
    set_velocity(godot::Vector2(to_right ? get_speed() : -get_speed(), godot::UtilityFunctions::randf_range(-150.0, 150.0)));
  }

  auto Ball::_physics_process(double const delta) -> void {
    auto collision = move_and_collide(get_velocity() * delta);
    if (collision.is_valid()) {
      set_velocity(get_velocity().bounce(collision->get_normal()));
    }
  }

} // namespace pong
