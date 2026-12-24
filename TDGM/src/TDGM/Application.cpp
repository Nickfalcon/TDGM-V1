#include <format>
#include "raylib.h"
#include "TDGM/Application.h"
#include "TDGM/DisplayScaling.h"


void tdgm::Application::Start()
{
    log::Init();

    TDGM_ASSERT(defaultWindowSettings.winWidth > 0 && defaultWindowSettings.winHeight > 0, "Window dimensions must be greater than zero");
    
    InitWindow(defaultWindowSettings.winWidth, defaultWindowSettings.winHeight, defaultWindowSettings.winTitle.c_str());

    TDGM_ASSERT(IsWindowReady(), "Failed to initialize the application window");
    tdgm::log::CallLog(tdgm::log::LogLevel::INFO, std::format("Application has been started and log has been initialized with window size: {}x{}, named: {}", defaultWindowSettings.winWidth, defaultWindowSettings.winHeight, defaultWindowSettings.winTitle));
} 
void tdgm::Application::Enter()
{
    TDGM_ASSERT(IsWindowReady(), "Call Start() before Enter()");

    tdgm::log::CallLog(tdgm::log::LogLevel::DEBUG, "Application has been entered");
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

    tdgm::log::CallLog(tdgm::log::LogLevel::INFO, "Application shutting down");

    tdgm::display::ShutDownScaling();
    CloseWindow();
    tdgm::log::Shutdown();
}

void tdgm::Application::Exit()
{
    shouldExit = true;
    tdgm::log::CallLog(tdgm::log::LogLevel::DEBUG, "Exit requested");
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
            tdgm::log::CallLog(tdgm::log::LogLevel::DEBUG, std::format("BORDERLESS_WINDOWED set to: {}", toggle));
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
                tdgm::log::CallLog(tdgm::log::LogLevel::WARNING, "Fullscreen state does not match the requested state");
            }

            tdgm::log::CallLog(tdgm::log::LogLevel::DEBUG, std::format("FULLSCREEN set to: {}", IsWindowFullscreen()));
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
                tdgm::log::CallLog(tdgm::log::LogLevel::WARNING, "Resizeable state does not match the requested state");
            }

            tdgm::log::CallLog(tdgm::log::LogLevel::DEBUG, std::format("RESIZEABLE set to: {}", IsWindowState(FLAG_WINDOW_RESIZABLE)));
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
                tdgm::log::CallLog(tdgm::log::LogLevel::WARNING, "vsync_hint state does not match the requested state");
            }

            tdgm::log::CallLog(tdgm::log::LogLevel::DEBUG, std::format("VSYNC_HINT set to: {}", IsWindowState(FLAG_VSYNC_HINT)));
            break;
    }
}