#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <format>

namespace tdgm
{
    namespace log
    {
        extern std::chrono::steady_clock::time_point startTime;

        void Init();
        double GetRuntime();

        enum class LogLevels
        {
            TRACE,
            DEBUG,
            INFO,
            WARNING,
            ERROR,
            FATAL
        };

        inline LogLevels logLevel = LogLevels::TRACE;

        std::string LogToString(LogLevels level);

        void CallLog(LogLevels level, std::string message);
    }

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