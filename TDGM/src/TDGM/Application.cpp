#include <iostream>
#include <format>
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

void tdgm::log::Init()
{
    startTime = std::chrono::steady_clock::now();
}

double tdgm::log::GetRuntime()
{
    auto elapsed = std::chrono::steady_clock::now() - startTime;
    return std::chrono::duration<double>(elapsed).count();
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

std::string tdgm::log::LogToString(LogLevels level)
{
    switch (level)
    {
    case LogLevels::TRACE:
        return "TRACE";
        break;
    case LogLevels::DEBUG:
        return "DEBUG";
        break;
    case LogLevels::INFO:
        return "INFO";
        break;
    case LogLevels::WARNING:
        return "WARNING";
        break;
    case LogLevels::ERROR:
        return "ERROR";
        break;
    case LogLevels::FATAL:
        return "FATAL";
        break;
    }

    return "UNKOWN";
}

void tdgm::log::CallLog(LogLevels level, std::string message)
{
    if (level < logLevel)
    {
        return;
    }

    // Runtime 
    const auto now = std::chrono::steady_clock::now();
    const auto elapsed = now - startTime;
    double runtime = std::chrono::duration<double>(elapsed).count();

    // Actual time
    const auto systemNow = std::chrono::system_clock::now();
    std::time_t currentTime = std::chrono::system_clock::to_time_t(systemNow);

    std::tm localTime{};
    localtime_s(&localTime, &currentTime);
    
    std::ostringstream timeStream;
    timeStream << std::put_time(&localTime, "%H:%M:%S");

    std::cout << std::format("[{}] [{:.3f}s] [{}] {}\n", timeStream.str(), runtime, LogToString(level), message);
} 