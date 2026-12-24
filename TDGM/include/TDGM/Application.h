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
        RESIZEABLE,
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
        explicit Application(int winX, int winY, std::string winName)
        {
            defaultWindowSettings.winWidth = winX;
            defaultWindowSettings.winHeight = winY;
            defaultWindowSettings.winTitle = winName;
        }
        ~Application() = default;
        
    private:
        bool isResizeable = false, isFullscreen = false, isBorderlessWindowed = false, isVsyncHint = false;

        inline static bool shouldExit = false;
    public:
        void Start();
        void Enter();
        static void Exit();

        void SetWindowFlag(WindowFlag flag, bool toggle);
    };    
}