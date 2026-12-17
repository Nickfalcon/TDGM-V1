#pragma once
#include <string>
#include <chrono>
#include "TDGM/Log.h"
#include "TDGM/Debug.h"
#include "TDGM/ApplicationLoop.h"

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
        struct DefultWindowSettings
        {
            int winWidth;
            int winHeight;
            std::string winTitle;
        };
        DefultWindowSettings defultWindowSettings;

    public:
        explicit Application(int winX, int winY, std::string winName)
        {
            log::logOutputOptions = log::LogOutputOptions::BOTH;

            defultWindowSettings.winWidth = winX;
            defultWindowSettings.winHeight = winY;
            defultWindowSettings.winTitle = winName;

            log::Init();
        }
        
    private:
        bool isResizeable = false, isFullscreen = false, isBorderlessWindowed = false, isVsyncHint = false;

    public:
        void Start();
        void Enter();

        void SetWindowFlag(WindowFlag flag, bool toggle);
    };    
}