#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include "printer/printer.h"
#include "logger/logger.h"
#include "config/config_manager.h"

int main(int argc, char** argv) {
  // Initialize configuration and logging
  auto& config = ConfigManager::getInstance();
  config.loadFromFile("printer.conf");
  
  auto& logger = Logger::getInstance();
  logger.setLogLevel(LogLevel::INFO);
  logger.setLogFile(config.getConfig().logFile);
  logger.enableConsoleOutput(true);
  
  LOG_INFO("=== Sample Printer App Started ===");
  LOG_INFO("Version 0.2.0 with logging and config management");
  
  std::cout << "Sample Printer App\n";
  std::cout << "Commands:\n  print <filename> [copies]\n  list\n  status <jobid>\n  help\n  exit\n";
  
  Printer printer;
  std::vector<PrintJob> jobs;
  std::string cmd;
  
  while (true) {
    std::cout << "> ";
    if (!(std::cin >> cmd)) break;
    
    if (cmd == "print") {
      std::string filename;
      int copies = 1;
      if (!(std::cin >> filename)) {
        LOG_WARNING("Print command: filename required");
        std::cout << "filename required\n";
        continue;
      }
      if (std::cin.peek() != '\n') {
        if (!(std::cin >> copies)) copies = 1;
      }
      
      PrintJob job = printer.createJob(filename, copies);
      if (job.state != "error") {
        jobs.push_back(job);
        std::cout << "Queued job #" << job.id << " [" << job.filename << "] copies=" << job.copies << "\n";
        
        std::thread([&printer, job]() mutable {
          printer.print(job);
        }).detach();
      } else {
        std::cout << "Error: " << job.errorMessage << "\n";
      }
    } else if (cmd == "list") {
      if (jobs.empty()) {
        std::cout << "No jobs in queue\n";
      } else {
        for (const auto& j : jobs) {
          std::cout << "#" << j.id << " " << j.filename << " x" << j.copies 
                    << " state=" << j.state;
          if (!j.errorMessage.empty()) {
            std::cout << " error=" << j.errorMessage;
          }
          std::cout << "\n";
        }
      }
    } else if (cmd == "status") {
      int jobid;
      if (!(std::cin >> jobid)) {
        std::cout << "job id required\n";
        continue;
      }
      bool found = false;
      for (const auto& j : jobs) {
        if (j.id == jobid) {
          std::cout << "Job #" << j.id << ": " << j.state << "\n";
          if (!j.errorMessage.empty()) {
            std::cout << "Error: " << j.errorMessage << "\n";
          }
          found = true;
          break;
        }
      }
      if (!found) {
        std::cout << "Job #" << jobid << " not found\n";
      }
    } else if (cmd == "help") {
      std::cout << "Commands:\n"
                << "  print <filename> [copies] - queue a print job\n"
                << "  list - list all jobs\n"
                << "  status <jobid> - check job status\n"
                << "  help - show this help\n"
                << "  exit - quit\n";
    } else if (cmd == "exit") {
      break;
    } else {
      LOG_WARNING("Unknown command: " + cmd);
      std::cout << "Unknown command. Type 'help'.\n";
    }
    std::cin.clear();
    std::string rest;
    std::getline(std::cin, rest);
  }
  
  LOG_INFO("=== Printer App Exiting ===");
  std::cout << "Exiting.\n";
  return 0;
}
