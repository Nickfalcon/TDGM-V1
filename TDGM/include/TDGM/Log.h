#pragma once

#include <chrono>
#include <string>

namespace tdgm::log
    {
        inline bool isEnabled = true;

        extern std::chrono::steady_clock::time_point startTime;

        void Init();
        double GetRuntime();

        enum class LogLevels
        {
            TRACE, // For detailed infomation, to track what the program is doing
            DEBUG, // Infomation useful for diagnosing problems
            INFO, // General info about program's operation
            WARNING, // Potential problem that doesn't prevent continued operation
            ERROR, // An operation failed, but the program can continue
            FATAL // Critical failure preventing safe program execution
        };

        inline LogLevels logLevel = LogLevels::TRACE;

        std::string LogToString(LogLevels level);

        void CallLog(LogLevels level, std::string message);
    }