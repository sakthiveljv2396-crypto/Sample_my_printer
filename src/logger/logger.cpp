#include "logger/logger.h"

Logger& Logger::getInstance() {
  static Logger instance;
  return instance;
}

Logger::Logger() : logLevel_(LogLevel::INFO), consoleOutput_(true) {}

Logger::~Logger() {
  if (logFile_.is_open()) {
    logFile_.close();
  }
}

void Logger::setLogFile(const std::string& filepath) {
  if (logFile_.is_open()) {
    logFile_.close();
  }
  logFile_.open(filepath, std::ios::app);
  if (!logFile_.is_open()) {
    error("Failed to open log file: " + filepath);
  }
}

std::string Logger::getCurrentTimestamp() const {
  auto now = std::chrono::system_clock::now();
  auto time = std::chrono::system_clock::to_time_t(now);
  std::stringstream ss;
  ss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
  return ss.str();
}

std::string Logger::levelToString(LogLevel level) const {
  switch (level) {
    case LogLevel::DEBUG: return "DEBUG";
    case LogLevel::INFO: return "INFO";
    case LogLevel::WARNING: return "WARNING";
    case LogLevel::ERROR: return "ERROR";
    default: return "UNKNOWN";
  }
}

void Logger::log(LogLevel level, const std::string& message) {
  if (level < logLevel_) return;
  
  std::string timestamp = getCurrentTimestamp();
  std::string levelStr = levelToString(level);
  std::string formatted = "[" + timestamp + "] [" + levelStr + "] " + message;
  
  if (consoleOutput_) {
    std::cout << formatted << std::endl;
  }
  
  if (logFile_.is_open()) {
    logFile_ << formatted << std::endl;
    logFile_.flush();
  }
}

void Logger::debug(const std::string& message) {
  log(LogLevel::DEBUG, message);
}

void Logger::info(const std::string& message) {
  log(LogLevel::INFO, message);
}

void Logger::warning(const std::string& message) {
  log(LogLevel::WARNING, message);
}

void Logger::error(const std::string& message) {
  log(LogLevel::ERROR, message);
}
