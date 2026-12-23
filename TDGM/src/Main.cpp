 #include <iostream>
#include "TDGM/Application.h"
#include "raylib.h"

int main()
{
    tdgm::Application game(1920, 1080, "Window!");
    game.Start();

    game.SetWindowFlag(tdgm::WindowFlag::BORDERLESS_WINDOWED, true);

    game.Enter();

    return 0;
}