# godot-pong-cpp

Learning Godot with Pong, this time in C++.

## Building

### Native (Linux)

```sh
cmake --preset linux-release
cmake --build --preset linux-release
```

### Cross-compiling for Windows (x86_64, from Linux)

Requires the mingw-w64 toolchain:

```sh
# Fedora
sudo dnf install mingw64-gcc-c++
# Debian / Ubuntu
sudo apt install g++-mingw-w64-x86-64
# Tumbleweed
sudo zypper install mingw64-cross-gcc-c++
```

Then build:

```sh
cmake --preset windows-mingw64-release
cmake --build --preset windows-mingw64-release
```

The extension DLL is placed in `bin/windows/` (e.g.
`pong.windows.template_release.x86_64.dll`). The C++ runtime is linked
statically by default (godot-cpp's `GODOTCPP_USE_STATIC_CPP`), so no
libstdc++/libgcc DLLs need to ship alongside it.

Presets are defined in `CMakePresets.json`; the Windows preset uses the
toolchain file `cmake/windows-x86_64-mingw.toolchain.cmake`.
