#pragma once

#include <string>
#include <fstream>
#include <iostream>
#include <sstream>
#include <chrono>
#include <memory>
#include <iomanip>

/// @brief Log levels for filtering output
enum class LogLevel {
  DEBUG = 0,     ///< Detailed diagnostic information
  INFO = 1,      ///< Informational messages
  WARNING = 2,   ///< Warning messages
  ERROR = 3      ///< Error messages
};

/// @brief Singleton logger for application-wide logging
class Logger {
public:
  /// @brief Get the logger singleton instance
  /// @return Reference to the Logger instance
  static Logger& getInstance();
  
  /// @brief Set the minimum log level
  /// @param level The LogLevel to filter by
  void setLogLevel(LogLevel level) { logLevel_ = level; }
  
  /// @brief Set output log file path
  /// @param filepath Path to the log file (will append)
  void setLogFile(const std::string& filepath);
  
  /// @brief Enable or disable console output
  /// @param enable true to output to console, false to disable
  void enableConsoleOutput(bool enable) { consoleOutput_ = enable; }
  
  /// @brief Log a debug message
  void debug(const std::string& message);
  
  /// @brief Log an info message
  void info(const std::string& message);
  
  /// @brief Log a warning message
  void warning(const std::string& message);
  
  /// @brief Log an error message
  void error(const std::string& message);

private:
  Logger();
  ~Logger();
  
  void log(LogLevel level, const std::string& message);
  std::string levelToString(LogLevel level) const;
  std::string getCurrentTimestamp() const;
  
  LogLevel logLevel_;           ///< Current log level filter
  bool consoleOutput_;          ///< Whether to output to console
  std::ofstream logFile_;       ///< Log file stream
};

/// @brief Convenience macro for debug logging
#define LOG_DEBUG(msg) Logger::getInstance().debug(msg)

/// @brief Convenience macro for info logging
#define LOG_INFO(msg) Logger::getInstance().info(msg)

/// @brief Convenience macro for warning logging
#define LOG_WARNING(msg) Logger::getInstance().warning(msg)

/// @brief Convenience macro for error logging
#define LOG_ERROR(msg) Logger::getInstance().error(msg)
