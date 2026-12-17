#include "raylib.h"
#include "TDGM/Application.h"

std::chrono::steady_clock::time_point tdgm::log::startTime;

void tdgm::Application::Start()
{
    InitWindow(defultWindowSettings.winWidth, defultWindowSettings.winHeight, defultWindowSettings.winTitle.c_str());
} 
void tdgm::Application::Enter()
{
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLANK);
        EndDrawing();
    }

    CloseWindow();
}

void tdgm::Application::SetWindowFlag(WindowFlag flag, bool toggle)
{
    switch (flag)
    {
        case WindowFlag::BORDERLESS_WINDOWED:
            if (toggle)
            {
                if(!isBorderlessWindowed)
                {
                    if (isFullscreen)
                    {
                        ToggleFullscreen();
                        isFullscreen = false;
                    }
                    ClearWindowState(FLAG_WINDOW_RESIZABLE);
                    ToggleBorderlessWindowed();
                    isBorderlessWindowed = true;
                }
            }
            else
            {
                if(isBorderlessWindowed)
                {
                    ToggleBorderlessWindowed();
                    isBorderlessWindowed = false;
                }
            }
            break;

        case WindowFlag::FULLSCREEN:
            if (toggle)
            {
                if (!isFullscreen)
                {
                    if (isBorderlessWindowed)
                    {
                        ToggleBorderlessWindowed();
                        isBorderlessWindowed = false;
                    }
                    ClearWindowState(FLAG_WINDOW_RESIZABLE);
                    ToggleFullscreen();
                    isFullscreen = true;
                }
            }
            else
            {
                if (isFullscreen)
                {
                    ToggleFullscreen();
                    isFullscreen = false;
                }
            }
            break;

        case WindowFlag::RESIZEABLE:
            if (toggle)
            {
                SetWindowState(FLAG_WINDOW_RESIZABLE);
            }
            else
            {
                ClearWindowState(FLAG_WINDOW_RESIZABLE);
            }
            break;

        case WindowFlag::VSYNC_HINT:
            if (toggle)
            {
                SetWindowState(FLAG_VSYNC_HINT);
            }
            else
            {
                ClearWindowState(FLAG_VSYNC_HINT);
            }
            break;
    }
}