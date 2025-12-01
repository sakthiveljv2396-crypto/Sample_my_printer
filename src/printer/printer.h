#pragma once
#include <string>
#include <atomic>

/// @brief Represents a print job with metadata
struct PrintJob {
  int id;                    ///< Unique job identifier
  std::string filename;      ///< File to print
  int copies;                ///< Number of copies
  std::string state;         ///< Job state: queued, printing, done, error
  std::string errorMessage;  ///< Error description if state is error
};

/// @brief Manages print job creation and execution
class Printer {
public:
  /// @brief Initialize the printer
  Printer();
  
  /// @brief Create a new print job
  /// @param filename The file to print (required)
  /// @param copies Number of copies (default: 1, must be 1-1000)
  /// @return PrintJob with unique ID and initial state
  /// @throws Validates filename and copy count
  PrintJob createJob(const std::string& filename, int copies = 1);
  
  /// @brief Execute print job asynchronously
  /// @param job The print job to execute
  void print(PrintJob job);
  
private:
  std::atomic<int> nextId_;  ///< Next job ID
  
  /// @brief Validate filename format and length
  /// @param filename The filename to validate
  /// @return true if valid, false otherwise
  bool validateFilename(const std::string& filename) const;
  
  /// @brief Validate copy count
  /// @param copies The number of copies
  /// @return true if valid (1-1000), false otherwise
  bool validateCopies(int copies) const;
};
