#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <format>
#include <iostream>
#include "TDGM/Log.h"

void tdgm::log::Init()
{
    startTime = std::chrono::steady_clock::now();
}
double tdgm::log::GetRuntime()
{
    auto elapsed = std::chrono::steady_clock::now() - startTime;
    return std::chrono::duration<double>(elapsed).count();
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
    if (!isEnabled)
    {
        return;
    }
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

    std::cout << std::format("[LOG] [{}] [{:.3f}s] [{}] >> {}\n", timeStream.str(), runtime, LogToString(level), message);
}