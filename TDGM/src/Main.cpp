#include <iostream>
#include "TDGM/Application.h"

int main()
{
    tdgm::Application game(1080, 1920, "Window!");
    game.Start();

    game.SetWindowFlag(tdgm::WindowFlag::RESIZEABLE, true);
    
    game.Enter();
    
    return 0;
}