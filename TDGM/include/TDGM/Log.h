#pragma once
#include <chrono>
#include <string>
#include <fstream>
#include <source_location>

namespace tdgm::log
    {
        inline bool isEnabled = true;
        extern std::chrono::steady_clock::time_point startTime;

        void Init();
        double GetRuntime();

        enum class LogOutputOption
        {
            CONSOLE,
            FILE,
            BOTH
        };

        inline LogOutputOption logOutputOption = LogOutputOption::BOTH;

        extern std::ofstream logFile;

        void Shutdown();

        enum class LogLevel
        {
            TRACE, // For detailed information, to track what the program is doing
            DEBUG, // Infomation useful for diagnosing problems
            INFO, // General info about program's operation
            WARNING, // Potential problem that doesn't prevent continued operation
            ERROR, // An operation failed, but the program can continue
            FATAL // Critical failure preventing safe program execution
        };

        inline LogLevel logLevel = LogLevel::TRACE;

        std::string LogToString(LogLevel level);

        void CallLog(LogLevel level, std::string message, std::source_location location = std::source_location::current());
    }