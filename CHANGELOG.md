# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [0.2.0] - 2025-12-01

### Added
- **Logging System**: Structured logging with file output and configurable log levels (DEBUG, INFO, WARNING, ERROR)
- **Configuration Management**: Support for configuration files with INI format
- **Enhanced Error Handling**: Input validation for filenames and copy counts with error messages
- **API Documentation**: Comprehensive Doxygen markup and documentation generation
- **Docker Support**: Dockerfile and deployment scripts for containerized deployment
- **Extended CLI**: Added `status` command to check individual job status
- **Job Error States**: Jobs can now transition to error state with descriptive error messages
- **Unit Tests**: 5 comprehensive unit tests covering all core functionality
- **CI/CD Pipeline**: GitHub Actions workflow for automated build and test

### Changed
- Refactored printer driver to include validation methods
- Improved main.cpp with logging and configuration support
- Updated CMakeLists.txt to include new modules (logger, config)
- Project version bumped to 0.2.0

### Fixed
- Improved error handling for invalid filenames
- Better handling of edge cases in copy count validation

### Documentation
- Added SDLC_DOCUMENTATION.md with complete lifecycle documentation
- Added Doxyfile for API documentation generation
- Added comprehensive comments to all public APIs
- Added troubleshooting and maintenance guides

## [0.1.0] - 2025-12-01

### Initial Release
- Basic C++ CLI printer application
- Job queue management
- Simple print job creation and execution
- Command-line interface (print, list, help, exit)
- Simulated printer driver
- Unit test framework
- GitHub Actions CI/CD setup

---

## Upgrade Guide

### From 0.1.0 to 0.2.0
1. Rebuild the project: `./build.sh`
2. (Optional) Create or update `printer.conf` with desired settings
3. Application logs will now write to `printer.log` by default
4. Status command available: `status <jobid>`

No breaking changes to CLI interface.

---

## Future Roadmap

### v0.3.0 (Planned)
- REST API server for remote job submission
- Web dashboard for job monitoring
- Database persistence for job history
- Performance metrics and monitoring

### v0.4.0 (Future)
- CUPS printer driver integration
- Real print queue management
- Job prioritization
- Multi-user support with roles

---

## Known Issues
- None currently known

## Contributors
- Development Team: GitHub Copilot

---

**Last Updated**: 2025-12-01
**Release Status**: Production Ready
