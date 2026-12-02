# Keep godot-cpp's own sources (including ~1000 generated binding files)
# out of the exported compile_commands.json. The directory-scoped
# CMAKE_EXPORT_COMPILE_COMMANDS below excludes this subtree from the
# compile database, so the LSP only sees this project's sources. godot-cpp
# headers are still indexed as system headers (SYSTEM keyword above), so
# definitions/navigation into the bindings keep working, but its source
# files don't produce LSP diagnostics.
set(CMAKE_EXPORT_COMPILE_COMMANDS OFF)
add_subdirectory(godot-cpp SYSTEM)
