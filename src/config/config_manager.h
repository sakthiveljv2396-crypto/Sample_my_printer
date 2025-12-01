#pragma once

#include <string>
#include <map>

struct PrinterConfig {
  std::string logLevel;
  std::string logFile;
  int maxQueueSize;
  int jobTimeoutSeconds;
  bool enableMetrics;
  std::string metricsFile;
};

class ConfigManager {
public:
  static ConfigManager& getInstance();
  
  bool loadFromFile(const std::string& filepath);
  bool saveToFile(const std::string& filepath) const;
  
  PrinterConfig getConfig() const { return config_; }
  void setConfig(const PrinterConfig& cfg) { config_ = cfg; }
  
  std::string getString(const std::string& key, const std::string& defaultValue = "");
  int getInt(const std::string& key, int defaultValue = 0);
  bool getBool(const std::string& key, bool defaultValue = false);

private:
  ConfigManager();
  PrinterConfig config_;
  std::map<std::string, std::string> configMap_;
};
