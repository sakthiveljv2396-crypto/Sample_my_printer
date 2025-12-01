FROM debian:trixie-slim

RUN apt-get update && apt-get install -y \
    cmake \
    build-essential \
    git \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY . .

RUN mkdir -p build && \
    cd build && \
    cmake .. && \
    cmake --build . --config Release

# Create config directory
RUN mkdir -p /app/config
COPY printer.conf /app/config/printer.conf

WORKDIR /app/build

ENTRYPOINT ["./printer_app"]
