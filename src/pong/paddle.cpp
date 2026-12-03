#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/object.hpp>
#include <godot_cpp/core/property_info.hpp>
#include <godot_cpp/variant/vector2.hpp>
#include <pong/paddle.hpp>

namespace pong {

  auto Paddle::_bind_methods() -> void {
    using ::godot::ClassDB;
    using ::godot::D_METHOD;
    using ::godot::PROPERTY_HINT_RANGE;
    using ::godot::PropertyInfo;
    using ::godot::Variant;
    ClassDB::bind_method(D_METHOD("get_speed"), &Paddle::get_speed);
    ClassDB::bind_method(D_METHOD("set_speed", "speed"), &Paddle::set_speed);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "speed", PROPERTY_HINT_RANGE, "10.0,1000.0,10.0"), "set_speed", "get_speed");

    ClassDB::bind_method(D_METHOD("get_up_action"), &Paddle::get_up_action);
    ClassDB::bind_method(D_METHOD("set_up_action", "up_action"), &Paddle::set_up_action);
    ADD_PROPERTY(PropertyInfo(Variant::STRING_NAME, "up_action"), "set_up_action", "get_up_action");

    ClassDB::bind_method(D_METHOD("get_down_action"), &Paddle::get_down_action);
    ClassDB::bind_method(D_METHOD("set_down_action", "down_action"), &Paddle::set_down_action);
    ADD_PROPERTY(PropertyInfo(Variant::STRING_NAME, "down_action"), "set_down_action", "get_down_action");
  }

  auto Paddle::set_speed(double const speed) -> void { m_speed = speed; }
  auto Paddle::get_speed() const -> double { return m_speed; }

  auto Paddle::set_up_action(godot::StringName const &up_action) -> void { m_up_action = up_action; }
  auto Paddle::get_up_action() const -> godot::StringName { return m_up_action; }

  auto Paddle::set_down_action(godot::StringName const &down_action) -> void { m_down_action = down_action; }
  auto Paddle::get_down_action() const -> godot::StringName { return m_down_action; }

  auto Paddle::_physics_process(double const delta) -> void {
    using ::godot::Input;
    using ::godot::Vector2;
    auto *p_input          = Input::get_singleton();
    double const direction = p_input->get_axis(m_up_action, m_down_action);
    move_and_collide(Vector2(0.0, direction * m_speed * delta));
  }

} // namespace pong
