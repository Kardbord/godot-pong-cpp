#ifndef PONG_COURT_HPP
#define PONG_COURT_HPP

#include "pong/side.hpp"
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/marker2d.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/wrapped.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <pong/ball.hpp>

namespace pong {

  class Court: public godot::Node2D {
    GDCLASS(Court, godot::Node2D)

  public:
    auto set_ball_path(godot::NodePath const &path) -> void;
    auto get_ball_path() const -> godot::NodePath;

    auto set_ball_spawn_path(godot::NodePath const &path) -> void;
    auto get_ball_spawn_path() const -> godot::NodePath;

    auto set_left_score_label_path(godot::NodePath const &path) -> void;
    auto get_left_score_label_path() const -> godot::NodePath;

    auto set_right_score_label_path(godot::NodePath const &path) -> void;
    auto get_right_score_label_path() const -> godot::NodePath;

    auto _ready() -> void override;

  protected:
    static auto _bind_methods() -> void;

    auto on_goal_scored(Side const side_scored_on) -> void;

  private:
    Ball *mp_ball{nullptr};
    godot::Marker2D *mp_ball_spawn{nullptr};
    godot::Label *mp_left_score_label{nullptr};
    godot::Label *mp_right_score_label{nullptr};

    godot::NodePath m_ball_path{};
    godot::NodePath m_ball_spawn_path{};
    godot::NodePath m_left_score_label_path{};
    godot::NodePath m_right_score_label_path{};

    int m_left_side_score{0};
    int m_right_side_score{0};
  };

} // namespace pong

#endif // PONG_COURT_HPP
