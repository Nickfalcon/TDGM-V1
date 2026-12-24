#include <iostream>
#include "TDGM/Application.h"
#include "raylib.h"

int main()
{
    tdgm::Application game(1920, 1080, "Window!");
    game.Start();

    game.SetWindowFlag(tdgm::WindowFlag::RESIZABLE, true);
    tdgm::display::SetScalingResolution(1920, 1080);
    tdgm::display::SetDisplayScalingMode(tdgm::display::DisplayScalingMode::FIT_ASPECT_RATIO);

    game.Enter();

    return 0;
}