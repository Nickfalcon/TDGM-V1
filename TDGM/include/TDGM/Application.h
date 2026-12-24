#pragma once
#include <string>
#include <chrono>
#include "TDGM/Log.h"
#include "TDGM/Debug.h"
#include "TDGM/ApplicationLoop.h"
#include "TDGM/DisplayScaling.h"

namespace tdgm
{
    enum class WindowFlag
    {
        RESIZABLE,
        FULLSCREEN,
        BORDERLESS_WINDOWED,
        VSYNC_HINT
    };

    class Application
    {
    private:
        // Only used at the start of the program
        struct DefaultWindowSettings
        {
            int winWidth;
            int winHeight;
            std::string winTitle;
        };
        DefaultWindowSettings defaultWindowSettings;

    public:
        explicit Application(int winWidth, int winHeight, std::string winTitle)
        {
            defaultWindowSettings.winWidth = winWidth;
            defaultWindowSettings.winHeight = winHeight;
            defaultWindowSettings.winTitle = winTitle;
        }
        ~Application() = default;

    private:
        bool isFullscreen = false, isBorderlessWindowed = false;

        inline static bool shouldExit = false;

    public:
        void Start();
        void Enter();
        static void Exit();

        void SetWindowFlag(WindowFlag flag, bool toggle);
    };
}