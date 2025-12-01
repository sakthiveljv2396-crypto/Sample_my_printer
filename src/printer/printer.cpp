#include "printer/printer.h"
#include "logger/logger.h"
#include "config/config_manager.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <algorithm>

Printer::Printer(): nextId_(1) {
  LOG_INFO("Printer initialized");
}

bool Printer::validateFilename(const std::string& filename) const {
  if (filename.empty()) {
    LOG_ERROR("Invalid filename: cannot be empty");
    return false;
  }
  if (filename.length() > 255) {
    LOG_ERROR("Invalid filename: too long");
    return false;
  }
  // Check for invalid characters
  if (filename.find('/') != std::string::npos || 
      filename.find('\\') != std::string::npos ||
      filename.find('\0') != std::string::npos) {
    LOG_ERROR("Invalid filename: contains illegal characters");
    return false;
  }
  return true;
}

bool Printer::validateCopies(int copies) const {
  if (copies <= 0 || copies > 1000) {
    LOG_ERROR("Invalid copies: must be between 1 and 1000");
    return false;
  }
  return true;
}

PrintJob Printer::createJob(const std::string& filename, int copies) {
  PrintJob job;
  job.id = nextId_.fetch_add(1);
  job.filename = filename;
  job.copies = copies;
  job.state = "queued";
  job.errorMessage = "";
  
  if (!validateFilename(filename)) {
    job.state = "error";
    job.errorMessage = "Invalid filename";
    LOG_ERROR("Job #" + std::to_string(job.id) + ": " + job.errorMessage);
    return job;
  }
  
  if (!validateCopies(copies)) {
    job.state = "error";
    job.errorMessage = "Invalid copy count";
    LOG_ERROR("Job #" + std::to_string(job.id) + ": " + job.errorMessage);
    return job;
  }
  
  LOG_INFO("Job #" + std::to_string(job.id) + " created: " + filename + " (copies=" + std::to_string(copies) + ")");
  return job;
}

void Printer::print(PrintJob job) {
  if (job.state == "error") {
    LOG_ERROR("Cannot print job #" + std::to_string(job.id) + ": " + job.errorMessage);
    return;
  }
  
  LOG_INFO("Starting job #" + std::to_string(job.id));
  job.state = "printing";
  
  try {
    for (int i = 0; i < job.copies; ++i) {
      std::this_thread::sleep_for(std::chrono::milliseconds(500));
      LOG_DEBUG("Job #" + std::to_string(job.id) + ": printing copy " + 
                std::to_string(i+1) + " of " + std::to_string(job.copies));
    }
    job.state = "done";
    LOG_INFO("Job #" + std::to_string(job.id) + " completed successfully");
  } catch (const std::exception& e) {
    job.state = "error";
    job.errorMessage = e.what();
    LOG_ERROR("Job #" + std::to_string(job.id) + " failed: " + std::string(e.what()));
  }
}
