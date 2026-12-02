#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>

#include <pong/register_types.hpp>

auto initialize_pong_module(::godot::ModuleInitializationLevel p_level)
    -> void {
  if (p_level != ::godot::MODULE_INITIALIZATION_LEVEL_SCENE) {
    return;
  }
}

auto uninitialize_pong_module(::godot::ModuleInitializationLevel p_level)
    -> void {
  if (p_level != ::godot::MODULE_INITIALIZATION_LEVEL_SCENE) {
    return;
  }
}

extern "C" {

auto GDE_EXPORT pong_library_init(
    GDExtensionInterfaceGetProcAddress p_get_proc_address,
    const GDExtensionClassLibraryPtr p_library,
    GDExtensionInitialization *r_initialization) -> GDExtensionBool {

  auto init_obj = ::godot::GDExtensionBinding::InitObject{
      p_get_proc_address, p_library, r_initialization};

  init_obj.register_initializer(initialize_pong_module);
  init_obj.register_terminator(uninitialize_pong_module);
  init_obj.set_minimum_library_initialization_level(
      godot::MODULE_INITIALIZATION_LEVEL_SCENE);

  return init_obj.init();
}

} // extern "C"
