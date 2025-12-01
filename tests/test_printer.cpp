#include "simple_test.h"
#include <printer/printer.h>
#include <iostream>
#include <cassert>

void test_printer_creates_jobs() {
  Printer printer;
  PrintJob job = printer.createJob("test.pdf", 1);
  
  assert(job.id == 1);
  assert(job.filename == "test.pdf");
  assert(job.copies == 1);
  assert(job.state == "queued");
}

void test_printer_increments_job_ids() {
  Printer printer;
  PrintJob job1 = printer.createJob("file1.pdf", 1);
  PrintJob job2 = printer.createJob("file2.pdf", 1);
  
  assert(job1.id == 1);
  assert(job2.id == 2);
}

void test_printer_handles_multiple_copies() {
  Printer printer;
  PrintJob job = printer.createJob("document.pdf", 5);
  
  assert(job.copies == 5);
  assert(job.filename == "document.pdf");
}

void test_print_job_default_state() {
  Printer printer;
  PrintJob job = printer.createJob("report.docx", 2);
  
  assert(job.state == "queued");
}

void test_print_job_valid_id() {
  Printer printer;
  PrintJob job = printer.createJob("test.txt", 1);
  
  assert(job.id > 0);
}

int main() {
  std::cout << "Running Printer Tests\n" << std::endl;
  
  int passed = 0, failed = 0;
  
  try {
    test_printer_creates_jobs();
    std::cout << "✓ test_printer_creates_jobs" << std::endl;
    passed++;
  } catch (const std::exception& e) {
    std::cout << "✗ test_printer_creates_jobs: " << e.what() << std::endl;
    failed++;
  }
  
  try {
    test_printer_increments_job_ids();
    std::cout << "✓ test_printer_increments_job_ids" << std::endl;
    passed++;
  } catch (const std::exception& e) {
    std::cout << "✗ test_printer_increments_job_ids: " << e.what() << std::endl;
    failed++;
  }
  
  try {
    test_printer_handles_multiple_copies();
    std::cout << "✓ test_printer_handles_multiple_copies" << std::endl;
    passed++;
  } catch (const std::exception& e) {
    std::cout << "✗ test_printer_handles_multiple_copies: " << e.what() << std::endl;
    failed++;
  }
  
  try {
    test_print_job_default_state();
    std::cout << "✓ test_print_job_default_state" << std::endl;
    passed++;
  } catch (const std::exception& e) {
    std::cout << "✗ test_print_job_default_state: " << e.what() << std::endl;
    failed++;
  }
  
  try {
    test_print_job_valid_id();
    std::cout << "✓ test_print_job_valid_id" << std::endl;
    passed++;
  } catch (const std::exception& e) {
    std::cout << "✗ test_print_job_valid_id: " << e.what() << std::endl;
    failed++;
  }
  
  std::cout << "\nResults: " << passed << " passed, " << failed << " failed" << std::endl;
  
  return failed > 0 ? 1 : 0;
}
