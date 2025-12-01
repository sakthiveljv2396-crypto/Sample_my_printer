cmake_minimum_required(VERSION 3.10)
project(SamplePrinterApp VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable testing
enable_testing()

set(SOURCES
  src/main.cpp
  src/printer/printer.cpp
  src/logger/logger.cpp
  src/config/config_manager.cpp
)

add_executable(printer_app ${SOURCES})
target_include_directories(printer_app PRIVATE src)

# Build tests
set(TEST_SOURCES
  tests/test_printer.cpp
  src/printer/printer.cpp
  src/logger/logger.cpp
  src/config/config_manager.cpp
)

add_executable(printer_tests ${TEST_SOURCES})
target_include_directories(printer_tests PRIVATE src tests)

# Register tests
add_test(NAME PrinterTests COMMAND printer_tests)
