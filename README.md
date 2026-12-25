# TDGM

## What Is TDGM:

TDGM is a lightweight 2D starter framework built on raylib, written in C++20. It handles the repetitive setup without forcing a structure on your game.

## Features:

- Window setup: borderless, fullscreen, resizable, VSync

- Display scaling with five modes

- Logging to console and file

- Assertions with an error dialog on Windows

- Dear ImGui integration through rlImGui

- Mouse position converted to game coordinates

## Documentation

TDGM uses obsidian for documentation, open 'Docs' folder with obsidian or view individual files:

- [Getting Started](Docs/Getting%20Started/1.%20Setup.md)
- [Decision Log](Docs/Decision%20Log.md)
- [Display Scaling](Docs/Display%20Scaling.md)
- [To Do](Docs/To%20Do.md)

## Building

Needs CMake and a C++20 compiler with std::format. Built and tested on Windows.

`cd TDGM`

`cmake -B build`

`cmake --build build`

## Usage

In `TDGM/src/Main.cpp`:

```cpp
tdgm::Application game(1920, 1080, "My Game");
game.Start();

tdgm::display::SetScalingResolution(320, 180);
tdgm::display::SetDisplayScalingMode(tdgm::display::DisplayScalingMode::FIT_ASPECT_RATIO);

game.Enter();
```

In `TDGM/src/Game.cpp`, define your game:

```cpp
void UpdateApp() { /* input and logic */ }
void RenderApp() { /* drawing */ }
void RenderOutOfScaling() { /* UI and ImGui, drawn at window resolution */ }
```

Call `tdgm::Application::Exit()` to quit.

## Credits

- CMake setup based on [raylibCmakeSetup](https://github.com/meemknight/raylibCmakeSetup) by meemknight (Low Level Game Dev)
- [raylib](https://github.com/raysan5/raylib)
- [Dear ImGui](https://github.com/ocornut/imgui)
- [rlImGui](https://github.com/raylib-extras/rlImGui)