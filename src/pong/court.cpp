#include <godot_cpp/classes/marker2d.hpp>
#include <godot_cpp/classes/object.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/error_macros.hpp>
#include <godot_cpp/core/object.hpp>
#include <godot_cpp/core/property_info.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/variant/variant.hpp>
#include <pong/court.hpp>
#include <pong/side.hpp>

namespace pong {

  auto Court::_bind_methods() -> void {
    using ::godot::ClassDB;
    using ::godot::D_METHOD;
    using ::godot::PropertyInfo;
    using ::godot::Variant;

    ClassDB::bind_method(D_METHOD("get_ball_path"), &Court::get_ball_path);
    ClassDB::bind_method(D_METHOD("set_ball_path"), &Court::set_ball_path);
    ADD_PROPERTY(PropertyInfo(Variant::NODE_PATH, "ball_path"), "set_ball_path", "get_ball_path");

    ClassDB::bind_method(D_METHOD("get_ball_spawn_path"), &Court::get_ball_spawn_path);
    ClassDB::bind_method(D_METHOD("set_ball_spawn_path"), &Court::set_ball_spawn_path);
    ADD_PROPERTY(PropertyInfo(Variant::NODE_PATH, "ball_spawn_path"), "set_ball_spawn_path", "get_ball_spawn_path");

    ClassDB::bind_method(D_METHOD("get_left_score_label_path"), &Court::get_left_score_label_path);
    ClassDB::bind_method(D_METHOD("set_left_score_label_path"), &Court::set_left_score_label_path);
    ADD_PROPERTY(PropertyInfo(Variant::NODE_PATH, "left_score_label_path"), "set_left_score_label_path", "get_left_score_label_path");

    ClassDB::bind_method(D_METHOD("get_right_score_label_path"), &Court::get_right_score_label_path);
    ClassDB::bind_method(D_METHOD("set_right_score_label_path"), &Court::set_right_score_label_path);
    ADD_PROPERTY(PropertyInfo(Variant::NODE_PATH, "right_score_label_path"), "set_right_score_label_path", "get_right_score_label_path");

    // Wired to the "goal_scored" event in the scene.
    ClassDB::bind_method(D_METHOD("on_goal_scored"), &Court::on_goal_scored);
  }

  auto Court::_ready() -> void {
    using ::godot::Callable;
    using ::godot::Label;
    using ::godot::Marker2D;
    using ::godot::Object;

    mp_ball = this->get_node<Ball>(m_ball_path);
    ERR_FAIL_NULL(mp_ball);

    mp_ball_spawn = this->get_node<Marker2D>(m_ball_spawn_path);
    ERR_FAIL_NULL(mp_ball_spawn);

    mp_left_score_label = this->get_node<Label>(m_left_score_label_path);
    ERR_FAIL_NULL(mp_left_score_label);

    mp_right_score_label = this->get_node<Label>(m_right_score_label_path);
    ERR_FAIL_NULL(mp_right_score_label);

    const auto serve_side = godot::UtilityFunctions::randf() < 0.5 ? PONG_SIDE_LEFT : PONG_SIDE_RIGHT;
    mp_ball->serve(mp_ball_spawn->get_position(), serve_side);
  }

  auto Court::on_goal_scored(Side const side_scored_on) -> void {
    switch (side_scored_on) {
      case PONG_SIDE_LEFT:
        ERR_FAIL_NULL(mp_right_score_label);
        mp_right_score_label->set_text(godot::vformat("%d", ++m_right_side_score));
        break;
      case PONG_SIDE_RIGHT:
        ERR_FAIL_NULL(mp_left_score_label);
        mp_left_score_label->set_text(godot::vformat("%d", ++m_left_side_score));
        break;
      default:
        ERR_FAIL_MSG(godot::vformat("Unhandled pong::Side in Court::on_goal_scored: %d", side_scored_on));
    }

    ERR_FAIL_NULL(mp_ball);
    ERR_FAIL_NULL(mp_ball_spawn);
    mp_ball->serve(mp_ball_spawn->get_position(), side_scored_on);
  }

  auto Court::set_ball_path(godot::NodePath const &path) -> void { m_ball_path = path; }

  auto Court::get_ball_path() const -> godot::NodePath { return m_ball_path; }

  auto Court::set_ball_spawn_path(godot::NodePath const &path) -> void { m_ball_spawn_path = path; }

  auto Court::get_ball_spawn_path() const -> godot::NodePath { return m_ball_spawn_path; }

  auto Court::set_left_score_label_path(godot::NodePath const &path) -> void { m_left_score_label_path = path; }

  auto Court::get_left_score_label_path() const -> godot::NodePath { return m_left_score_label_path; }

  auto Court::set_right_score_label_path(godot::NodePath const &path) -> void { m_right_score_label_path = path; }

  auto Court::get_right_score_label_path() const -> godot::NodePath { return m_right_score_label_path; }

} // namespace pong
