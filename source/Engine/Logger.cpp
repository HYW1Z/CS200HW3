/**
 * \file
 * \author Rudy Castan
 * \author Jonathan Holmes
 * \author Ginam park
 * \date 2025 Fall
 * \par CS200 Computer Graphics I
 * \copyright DigiPen Institute of Technology
 */

#include "Logger.hpp"
#include <iomanip>
#include <iostream>
#include <sstream>

namespace CS230
{
    Logger::Logger(Severity severity, bool use_console, std::chrono::system_clock::time_point start_time)
        : min_severity(severity), log_to_console(use_console), starttime(start_time)
    {
        severity_map = {
            { Severity::Verbose, "VERBOSE" },
            {   Severity::Debug,   "DEBUG" },
            {   Severity::Event,   "EVENT" },
            {   Severity::Error,   "ERROR" }
        };
    }

    void Logger::LogError(std::string text)
    {
        Log(Severity::Error, text);
    }

    void Logger::LogEvent(std::string text)
    {
        Log(Severity::Event, text);
    }

    void Logger::LogDebug(std::string text)
    {
        Log(Severity::Debug, text);
    }

    void Logger::LogVerbose(std::string text)
    {
        Log(Severity::Verbose, text);
    }

    void Logger::Log(Severity severity, const std::string& text)
    {
        if (severity < min_severity)
        {
            return;
        }
        auto now        = std::chrono::system_clock::now();
        auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(now - starttime).count();

        std::stringstream log_stream;
        log_stream << std::setw(8) << std::setfill('0') << elapsed_ms << "ms "
                   << "[" << severity_map.at(severity) << "]: " // 맵을 사용해 Severity 문자열을 가져옵니다.
                   << text << std::endl;

        std::string log_message = log_stream.str();

        if (log_to_console)
        {
            if (severity == Severity::Error)
            {
                std::cerr << log_message;
            }
            else
            {
                std::cout << log_message;
            }
        }

        if (log_file.is_open())
        {
            log_file << log_message;
            log_file.flush();
        }
    }

}