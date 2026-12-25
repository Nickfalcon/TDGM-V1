# TDGM

## What Is TDGM:

TDGM is a lightweight 2D starter framework built on raylib, written in C++20. It handles the repetitive setup without forcing a structure on your game.

## Features:

- Window setup: borderless, fullscreen, resizable, VSync

- Display scaling with five modes

- Logging to console and file

- Assertions with an error dialog on Windows

## Building

Needs CMake and a C++20 compiler with std::format. Built and tested on Windows.

`cmake -B build`

`cmake --build build`

## Usage

In `src/Main.cpp`:

```cpp
tdgm::Application game(1920, 1080, "My Game");
game.Start();

tdgm::display::SetScalingResolution(320, 180);
tdgm::display::SetDisplayScalingMode(tdgm::display::DisplayScalingMode::FIT_ASPECT_RATIO);

game.Enter();
```



In `src/Game.cpp`, define your game:

```cpp
void UpdateApp() { /* input and logic */ }
void RenderApp() { /* drawing */ }
void RenderOutOfScaling() { /* UI and ImGui, drawn at window resolution */ }
```

Call `tdgm::Application::Exit()` to quit.
