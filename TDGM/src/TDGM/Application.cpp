#include "raylib.h"
#include "TDGM/Application.h"

void tdgm::Application::Start()
{
    InitWindow(defultWindowSettings.winWidth, defultWindowSettings.winHeight, defultWindowSettings.winTitle.c_str());
}

void tdgm::Application::Enter()
{

}

void tdgm::Application::SetWindowFlag(WindowFlag flag, bool toggle)
{
switch (flag)
{
    case WindowFlag::BORDERLESS_WINDOWED:
    if(isFullscreen)
    {
        ToggleFullscreen();
    }
    ToggleBorderlessWindowed();
    isResizeable = true;
    break;

    case WindowFlag::FULLSCREEN:
    if (isBorderlessWindowed)
    {
        ToggleBorderlessWindowed();
    }
    ToggleFullscreen();
    isFullscreen = true;
    break;

    case WindowFlag::RESIZEABLE:
    
    break;

    case WindowFlag::VSYNC_HINT:
    break;
}
}