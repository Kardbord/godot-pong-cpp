cmake_minimum_required(VERSION 4.5)

file(READ "VERSION" PROJECT_VERSION)
string(STRIP "${PROJECT_VERSION}" PROJECT_VERSION)
project(pong
  VERSION ${PROJECT_VERSION}
  LANGUAGES C CXX
  DESCRIPTION "Pong written in C++ with godot"
  HOMEPAGE_URL "https://github.com/Kardbord/godot-pong-cpp/tree/main"
)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE "" STRING)
endif()

set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(GODOTCPP_API_VERSION "4.7")

include_directories(src)
set("${PROJECT_NAME}_SRC"
  src/pong/ball.cpp
  src/pong/ball.hpp
  src/pong/ball_spawn.cpp
  src/pong/ball_spawn.hpp
  src/pong/court.cpp
  src/pong/court.hpp
  src/pong/goal_area.cpp
  src/pong/goal_area.hpp
  src/pong/paddle.cpp
  src/pong/paddle.hpp
  src/pong/wall.cpp
  src/pong/wall.hpp
  src/register_types.cpp
  src/register_types.hpp
)

add_library(${PROJECT_NAME} SHARED "${${PROJECT_NAME}_SRC}")
target_compile_options(${PROJECT_NAME} PUBLIC
  -Wall
  -Wextra
  -Wpedantic
  -Werror
  $<$<CONFIG:RELEASE>:-O3>
  $<$<CONFIG:RELEASE>:-ffast-math>
  $<$<CONFIG:DEBUG>:-O0>
  $<$<CONFIG:DEBUG>:-ggdb3>
)

add_subdirectory(external SYSTEM)

# Create the gen directory at configure time so IDEs can see generated
# headers immediately after generate_bindings
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/godot-cpp/gen/include")

# Add godot-cpp's module path and include the exported functions.
# This is made available for documentation generation
set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${godot-cpp_SOURCE_DIR}/cmake")
include(GodotCPPModule)

# The godot-cpp target has some useful properties attached that can be
# retrieved like so.
get_target_property(GODOTCPP_SUFFIX godot::cpp GODOTCPP_SUFFIX)
get_target_property(GODOTCPP_PLATFORM godot::cpp GODOTCPP_PLATFORM)

target_link_libraries(${PROJECT_NAME} PRIVATE godot::cpp)
set_target_properties(${PROJECT_NAME} PROPERTIES
  CXX_STANDARD 17
  RUNTIME_OUTPUT_DIRECTORY "$<1:${PROJECT_SOURCE_DIR}/bin/${GODOTCPP_PLATFORM}>"
  PREFIX ""
  OUTPUT_NAME "${PROJECT_NAME}${GODOTCPP_SUFFIX}"
)

set(GODOT_PROJECT_BINARY_DIR "${PROJECT_SOURCE_DIR}/bin/${GODOTCPP_PLATFORM}")
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy "$<TARGET_FILE:${PROJECT_NAME}>" "${GODOT_PROJECT_BINARY_DIR}/$<TARGET_FILE_NAME:${PROJECT_NAME}>"
)

if(CMAKE_EXPORT_COMPILE_COMMANDS)
  if(CMAKE_CROSSCOMPILING)
    # A cross-compile database (e.g. mingw-w64 from Linux) is useless to an
    # LSP running on the host: the driver and target differ and the target
    # standard library headers are typically not resolvable, producing bogus
    # errors (e.g. 'cstdint' file not found). Leave the existing LSP database
    # untouched instead of clobbering it with this preset's flags.
    message(STATUS "Skipping LSP compile_commands.json symlink (cross-compile preset)")
  else()
    # Symlink this preset's compile database into build/ so the LSP can find it.
    execute_process(
      COMMAND ${CMAKE_COMMAND} -E create_symlink "${PROJECT_BINARY_DIR}/compile_commands.json" "${PROJECT_BINARY_DIR}/../compile_commands.json"
    )
  endif()
endif()
