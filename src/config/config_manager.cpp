#include "config/config_manager.h"
#include "logger/logger.h"
#include <fstream>
#include <sstream>

ConfigManager& ConfigManager::getInstance() {
  static ConfigManager instance;
  return instance;
}

ConfigManager::ConfigManager() {
  config_.logLevel = "INFO";
  config_.logFile = "printer.log";
  config_.maxQueueSize = 100;
  config_.jobTimeoutSeconds = 3600;
  config_.enableMetrics = true;
  config_.metricsFile = "metrics.json";
}

bool ConfigManager::loadFromFile(const std::string& filepath) {
  std::ifstream file(filepath);
  if (!file.is_open()) {
    LOG_WARNING("Config file not found: " + filepath + ". Using defaults.");
    return false;
  }
  
  std::string line;
  while (std::getline(file, line)) {
    if (line.empty() || line[0] == '#') continue;
    
    size_t pos = line.find('=');
    if (pos == std::string::npos) continue;
    
    std::string key = line.substr(0, pos);
    std::string value = line.substr(pos + 1);
    
    // Trim whitespace
    key.erase(0, key.find_first_not_of(" \t"));
    key.erase(key.find_last_not_of(" \t") + 1);
    value.erase(0, value.find_first_not_of(" \t"));
    value.erase(value.find_last_not_of(" \t") + 1);
    
    configMap_[key] = value;
    
    if (key == "logLevel") config_.logLevel = value;
    else if (key == "logFile") config_.logFile = value;
    else if (key == "maxQueueSize") config_.maxQueueSize = std::stoi(value);
    else if (key == "jobTimeoutSeconds") config_.jobTimeoutSeconds = std::stoi(value);
    else if (key == "enableMetrics") config_.enableMetrics = (value == "true");
    else if (key == "metricsFile") config_.metricsFile = value;
  }
  
  file.close();
  LOG_INFO("Config loaded from: " + filepath);
  return true;
}

bool ConfigManager::saveToFile(const std::string& filepath) const {
  std::ofstream file(filepath);
  if (!file.is_open()) {
    LOG_ERROR("Failed to open config file for writing: " + filepath);
    return false;
  }
  
  file << "# Printer Application Configuration\n";
  file << "logLevel=" << config_.logLevel << "\n";
  file << "logFile=" << config_.logFile << "\n";
  file << "maxQueueSize=" << config_.maxQueueSize << "\n";
  file << "jobTimeoutSeconds=" << config_.jobTimeoutSeconds << "\n";
  file << "enableMetrics=" << (config_.enableMetrics ? "true" : "false") << "\n";
  file << "metricsFile=" << config_.metricsFile << "\n";
  
  file.close();
  LOG_INFO("Config saved to: " + filepath);
  return true;
}

std::string ConfigManager::getString(const std::string& key, const std::string& defaultValue) {
  auto it = configMap_.find(key);
  return it != configMap_.end() ? it->second : defaultValue;
}

int ConfigManager::getInt(const std::string& key, int defaultValue) {
  auto it = configMap_.find(key);
  if (it != configMap_.end()) {
    try {
      return std::stoi(it->second);
    } catch (...) {
      LOG_WARNING("Invalid integer value for key: " + key);
    }
  }
  return defaultValue;
}

bool ConfigManager::getBool(const std::string& key, bool defaultValue) {
  auto it = configMap_.find(key);
  if (it != configMap_.end()) {
    return it->second == "true" || it->second == "1";
  }
  return defaultValue;
}
