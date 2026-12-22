#include <format>
#include "raylib.h"
#include "TDGM/Application.h"
#include "TDGM/DisplayScaling.h"


void tdgm::Application::Start()
{
    log::Init();

    TDGM_ASSERT(defultWindowSettings.winWidth > 0 && defultWindowSettings.winHeight > 0, "Window dimensions must be greater than zero");
    
    InitWindow(defultWindowSettings.winWidth, defultWindowSettings.winHeight, defultWindowSettings.winTitle.c_str());

    TDGM_ASSERT(IsWindowReady(), "Failed to initialize the application window");
    tdgm::log::CallLog(tdgm::log::LogLevels::INFO, std::format("Application has been started and log has been initialized with window size: {}x{}, named: {}", defultWindowSettings.winWidth, defultWindowSettings.winHeight, defultWindowSettings.winTitle));
} 
void tdgm::Application::Enter()
{
    tdgm::log::CallLog(tdgm::log::LogLevels::DEBUG, "Application has been entered");
    while (!WindowShouldClose() && !shouldExit)
    {
        // Update
        tdgm::display::UpdateScaling();
        UpdateApp();

        if (shouldExit)
        {
            break;
        }
        
        // Begin drawing
        BeginDrawing();
        ClearBackground(BLACK);

        tdgm::display::BeginScaling();

        // Game drawing
        RenderApp();

        // Finish scaling
        tdgm::display::EndScaling();
        EndDrawing();
    }

    tdgm::log::CallLog(tdgm::log::LogLevels::INFO, "Application shuting down");

    tdgm::display::ShutDownScaling();
    tdgm::log::Shutdown();
    CloseWindow();
}

void tdgm::Application::Exit()
{
    shouldExit = true;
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
            tdgm::log::CallLog(tdgm::log::LogLevels::DEBUG, std::format("BORDERLESS_WINDOWED set to: {}", toggle));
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
                    isFullscreen = IsWindowFullscreen();
                }
            }
            else
            {
                if (isFullscreen)
                {
                    ToggleFullscreen();
                    isFullscreen = IsWindowFullscreen();
                }
            }

            if (IsWindowFullscreen() != toggle)
            {
                tdgm::log::CallLog(tdgm::log::LogLevels::WARNING, "Fullscreen state does not match the requested state");
            }

            tdgm::log::CallLog(tdgm::log::LogLevels::DEBUG, std::format("FULLSCREEN set to: {}", IsWindowFullscreen()));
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

            if (IsWindowState(FLAG_WINDOW_RESIZABLE) != toggle)
            {
                tdgm::log::CallLog(tdgm::log::LogLevels::WARNING, "Resizeable state does not match the requested state");
            }

            tdgm::log::CallLog(tdgm::log::LogLevels::DEBUG, std::format("RESIZEABLE set to: {}", IsWindowState(FLAG_WINDOW_RESIZABLE)));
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

            if (IsWindowState(FLAG_VSYNC_HINT) != toggle)
            {
                tdgm::log::CallLog(tdgm::log::LogLevels::WARNING, "vsync_hint state does not match the requested state");
            }

            tdgm::log::CallLog(tdgm::log::LogLevels::DEBUG, std::format("VSYNC_HINT set to: {}", IsWindowState(FLAG_VSYNC_HINT)));
            break;
    }
}