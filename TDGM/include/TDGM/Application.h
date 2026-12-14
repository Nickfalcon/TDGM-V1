#include <string>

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
        }

    private:
        bool isResizeable, isFullscreen, isBorderlessWindowed, isVsyncHint;

    public:
        void Start();
        void Enter();

        void SetWindowFlag(WindowFlag flag, bool toggle);
    };
}