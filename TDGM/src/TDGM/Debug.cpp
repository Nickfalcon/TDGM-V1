#include "TDGM/Debug.h"
#include "TDGM/Log.h"

#include <string>
#include <cstdlib>

#ifdef _WIN32
  #include <Windows.h>

  // Stop assert macro from clashing with the LogLevel enums
  #ifdef ERROR
  #undef ERROR
  #endif

#endif

void tdgm::debug::Assert(const char* condition, const char* message, const char* file, int line)
{
    std::string error = "Assertion Failed!\n" "Condition: " + std::string(condition) + "\nMessage: " + std::string(message) + "\nFile: " + std::string(file) + "\nLine: " + std::to_string(line);

    tdgm::log::CallLog(tdgm::log::LogLevel::FATAL, error);

    if (showAssertDialog)
    {
      #ifdef _WIN32
        MessageBoxA(nullptr, error.c_str(), "TDGM Fatal Assertion", MB_OK | MB_ICONERROR);
      #endif
    }
    
    std::abort();
}