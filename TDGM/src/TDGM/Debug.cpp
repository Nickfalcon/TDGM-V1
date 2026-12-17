#include "TDGM/Debug.h"
#include "TDGM/Log.h"

#include <Windows.h>

// Stop assert macro from clashing with the LogLevel enums
#ifdef ERROR
#undef ERROR
#endif

void tdgm::debug::Assert(const char* condition, const char* message)
{
    std::string error = "Assertion Failed!\n" "Condition: " + std::string(condition) + "\nMessage: " + std::string(message);

    tdgm::log::CallLog(tdgm::log::LogLevels::FATAL, error);

    if (showAssertDialog)
    {
      MessageBoxA(nullptr, error.c_str(), "TDGM Fatal Assertion", MB_OK | MB_ICONERROR);
    }
    
    std::abort();
}