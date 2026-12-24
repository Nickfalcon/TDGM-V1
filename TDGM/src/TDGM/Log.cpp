#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <iostream>
#include <filesystem>
#include <fstream>
#include <format>
#include "raylib.h"
#include "TDGM/Log.h"

std::chrono::steady_clock::time_point tdgm::log::startTime;
std::ofstream tdgm::log::logFile;

void tdgm::log::Init()
{
    startTime = std::chrono::steady_clock::now();

    if (!isEnabled)
    {
        return;
    }

    if (logOutput == LogOutput::FILE || logOutput == LogOutput::BOTH)
    {
        std::filesystem::path logDirectory = std::filesystem::path(GetApplicationDirectory()) / "logs";
        std::error_code errorCode;

        std::filesystem::create_directories(logDirectory, errorCode);

        if (errorCode)
        {
            std::cerr << "TDGM: Failed to create logs dir" << errorCode.message() << "\n";

            return;
        }

        auto now = std::chrono::system_clock::now();
        std::time_t currentTime = std::chrono::system_clock::to_time_t(now);
        std::tm localTime{};

        #ifdef _WIN32
            localtime_s(&localTime, &currentTime);
        #else
            localtime_r(&currentTime, &localTime);
        #endif
        
        std::ostringstream fileName;

        fileName << "LOG_" << std::put_time(&localTime, "%d-%m-%Y_%H-%M-%S") << ".log";

        std::filesystem::path logPath = logDirectory / fileName.str();

        int counter = 2;

        while (std::filesystem::exists(logPath))
        {
            logPath = logDirectory / (fileName.str().substr(0, fileName.str().size() - 4) + "_" + std::to_string(counter++) + ".log");
        }

        logFile.open(logPath, std::ios::out | std::ios::app);

        if (!logFile.is_open())
        {
            std::cerr << "TDGM: Failed to open log file!\n";
        }
    }
}

double tdgm::log::GetRuntime()
{
    auto elapsed = std::chrono::steady_clock::now() - startTime;
    return std::chrono::duration<double>(elapsed).count();
}

void tdgm::log::Shutdown()
{
    if (logFile.is_open())
    {
        logFile.flush();
        logFile.close();
    }
}

std::string tdgm::log::LogToString(LogLevel level)
{
    switch (level)
    {
    case LogLevel::TRACE:
        return "TRACE";
        break;
    case LogLevel::DEBUG:
        return "DEBUG";
        break;
    case LogLevel::INFO:
        return "INFO";
        break;
    case LogLevel::WARNING:
        return "WARNING";
        break;
    case LogLevel::ERROR:
        return "ERROR";
        break;
    case LogLevel::FATAL:
        return "FATAL";
        break;
    }

    return "UNKNOWN";
}

static const char *LevelColour(tdgm::log::LogLevel level)
{
    using enum tdgm::log::LogLevel;

    switch (level)
    {
    case TRACE:
        return "\033[90m"; // Grey

    case DEBUG:
        return "\033[36m"; // Cyan

    case INFO:
        return "\033[32m"; // Green

    case WARNING:
        return "\033[33m"; // Yellow

    case ERROR:
        return "\033[31m"; // Red

    case FATAL:
        return "\033[97;41m"; // White on red
    }

    return "";
}

void tdgm::log::CallLog(LogLevel level, std::string message, std::source_location location)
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

    #ifdef _WIN32
        localtime_s(&localTime, &currentTime);
    #else
        localtime_r(&currentTime, &localTime);
    #endif

    std::ostringstream timeStream;
    timeStream << std::put_time(&localTime, "%H:%M:%S");

    std::string fileName = std::filesystem::path(location.file_name()).filename().string();

    std::string formattedMessage = std::format("[LOG] [{}] [{:.3f}s] [{}] [{}:{}] >> {}\n", timeStream.str(), runtime, LogToString(level), fileName, location.line(), message);

    if (logOutput == LogOutput::CONSOLE || logOutput == LogOutput::BOTH)
    {
        std::cout << LevelColour(level) << formattedMessage << "\033[0m";
    }

    if (logOutput == LogOutput::FILE || logOutput == LogOutput::BOTH)
    {
        if (logFile.is_open())
        {
            logFile << formattedMessage;
            logFile.flush();
        }
    }
}