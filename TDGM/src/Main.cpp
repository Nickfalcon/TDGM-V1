 #include <iostream>
#include "TDGM/Application.h"
#include "raylib.h"

int main()
{
    tdgm::Application game(1920, 1080, "Window!");
    game.Start();

    tdgm::log::logLevel = tdgm::log::LogLevels::TRACE;
    tdgm::log::CallLog(tdgm::log::LogLevels::TRACE, "Engine started");
    tdgm::log::CallLog(tdgm::log::LogLevels::WARNING, "Test");
    game.SetWindowFlag(tdgm::WindowFlag::RESIZEABLE, true);
    //TDGM_ASSERT(2 == 1, "TEST");

    tdgm::display::SetScalingResolution(1920, 1080);
    tdgm::display::SetDisplayScalingMode(tdgm::display::DisplayScalingModes::INTEGER_SCALING);
    tdgm::display::SetScalingFilter(tdgm::display::ScalingFilter::POINT);

    game.Enter();

    return 0;
}