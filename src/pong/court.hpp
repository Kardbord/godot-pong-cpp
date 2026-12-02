#ifndef PONG_COURT_HPP
#define PONG_COURT_HPP

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/wrapped.hpp>

namespace pong {

  class Court: public godot::Node2D {
    GDCLASS(Court, godot::Node2D)

  protected:
    static auto _bind_methods() -> void;
  };

} // namespace pong

#endif // PONG_COURT_HPP
