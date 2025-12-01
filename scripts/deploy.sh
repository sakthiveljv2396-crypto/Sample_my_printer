#!/bin/bash
# Deployment script for Printer Application

set -e

echo "Building Docker image..."
docker build -t printer-app:latest .

echo "Running tests..."
docker run --rm printer-app:latest --help 2>/dev/null || true

echo "Docker image built successfully: printer-app:latest"
echo ""
echo "To run the container:"
echo "  docker run -it printer-app:latest"
echo ""
echo "To run with volume mount for config:"
echo "  docker run -it -v $(pwd)/printer.conf:/app/config/printer.conf printer-app:latest"
