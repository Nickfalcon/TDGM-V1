#include <iostream>
#include "TDGM/Application.h"

int main()
{
    tdgm::Application game(1920, 1080, "Window!");
    game.Start();

    game.SetWindowFlag(tdgm::WindowFlag::RESIZEABLE, true);
    
    tdgm::log::logLevel = tdgm::log::LogLevels::TRACE;

    game.Enter();
    
    return 0;
}