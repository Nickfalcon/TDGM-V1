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

    if (logOutputOptions == LogOutputOptions::FILE || logOutputOptions == LogOutputOptions::BOTH)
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
        localtime_s(&localTime, &currentTime);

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

    std::string formattedMessage = std::format("[LOG] [{}] [{:.3f}s] [{}] >> {}\n", timeStream.str(), runtime, LogToString(level), message);

    if (logOutputOptions == LogOutputOptions::CONSOLE || logOutputOptions == LogOutputOptions::BOTH)
    {
        std::cout << formattedMessage;
    }

    if (logOutputOptions == LogOutputOptions::FILE || logOutputOptions == LogOutputOptions::BOTH)
    {
        if (logFile.is_open())
        {
            logFile << formattedMessage;
            logFile.flush();
        }
    }
}