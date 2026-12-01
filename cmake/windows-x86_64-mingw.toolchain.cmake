# Cross-compilation toolchain: Windows x86_64 via mingw-w64 (from a Linux host)
#
# Usage:
#   cmake -B build/windows-mingw64 -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/windows-x86_64-mingw.toolchain.cmake
# or via the preset: cmake --preset windows-mingw64
#
# Setting CMAKE_SYSTEM_NAME to Windows makes godot-cpp apply its
# Windows configuration (see external/godot-cpp/cmake/windows.cmake),
# including static C++ runtime linking by default (GODOTCPP_USE_STATIC_CPP),
# so the resulting .dll does not depend on libstdc++/libgcc DLLs.
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR AMD64) # mapped by godot-cpp to arch "x86_64"

set(TOOLCHAIN_PREFIX x86_64-w64-mingw32)
find_program(CMAKE_C_COMPILER ${TOOLCHAIN_PREFIX}-gcc)
find_program(CMAKE_CXX_COMPILER ${TOOLCHAIN_PREFIX}-g++)
find_program(CMAKE_RC_COMPILER ${TOOLCHAIN_PREFIX}-windres)

set(CMAKE_FIND_ROOT_PATH /usr/${TOOLCHAIN_PREFIX})
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
