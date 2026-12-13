#include <string>

namespace TDGM
{
    class Application
    {
        private:
        struct DefultWindowSettings
        {
            int winWidth;
            int winHeight;
            std::string winName;
        };
        DefultWindowSettings defultWindowSettings;

        public:
        Application(int winX, int winY, std::string winTitle)
        {
            defultWindowSettings
        }
    }
}