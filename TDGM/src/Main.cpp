 #include <iostream>
#include "TDGM/Application.h"
#include "raylib.h"

int main()
{
    tdgm::Application game(1920, 1080, "Window!");
    game.Start();

    tdgm::log::logLevel = tdgm::log::LogLevels::TRACE;
    tdgm::log::CallLog(tdgm::log::LogLevels::TRACE, "Engine started");

    game.SetWindowFlag(tdgm::WindowFlag::RESIZEABLE, true);

    game.Enter();


    return 0;
}