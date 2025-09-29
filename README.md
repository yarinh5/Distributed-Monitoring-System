# Distributed Monitoring System

A monitoring system I built to track multiple servers. Still has some bugs but the basic functionality works.

## What it does

- Agents collect metrics from servers and send to collector
- Collector processes the data and shows status
- HTTP API to query status (when it works)
- Real-time monitoring every 2 seconds

## Current Status

- v1.0 - Basic functionality works
- v1.1 - Added gRPC communication (still buggy)
- v1.2 - Added HTTP API (needs testing)

## Known Issues

- Connection between agent and collector sometimes fails
- Memory usage keeps growing (TODO: fix memory leak)
- HTTP server crashes occasionally
- Status calculation is not always accurate

## How it works

```
Agent (collects data) → Collector (processes) → HTTP API (queries)
```

### Agent
- Collects CPU, memory, health data
- Sends to collector (when connection works)
- Sends heartbeats every 10 seconds

### Collector  
- Receives data from agents
- Calculates if nodes are OK/WARNING/CRITICAL
- Stores recent status history
- Provides HTTP API (when it doesn't crash)

### Status Calculator
- Checks if metrics are above thresholds
- CPU > 80% = WARNING, > 95% = CRITICAL
- Memory > 85% = WARNING, > 95% = CRITICAL

## Building

### Prerequisites
- C++20 compiler (GCC 10+, Clang 12+, MSVC 2019+)
- CMake 3.20+
- gRPC and Protocol Buffers
- SQLite3
- GoogleTest (for tests)
- cpp-httplib (for HTTP server)

### Quick Start
```bash
# Clone and build
git clone <repository-url>
cd distributed-monitoring-system
mkdir build && cd build
cmake ..
make

# Run (in separate terminals)
./collector
./agent
```

### Dependencies
```bash
# Ubuntu/Debian
sudo apt-get install libgrpc++-dev libprotobuf-dev protobuf-compiler-grpc libsqlite3-dev libgtest-dev libhttplib-dev

# Windows (vcpkg)
vcpkg install grpc protobuf sqlite3 gtest httplib
```

## Usage

### Running the system

```bash
# Terminal 1 - Start collector
./collector

# Terminal 2 - Start agent  
./agent node-001 "My Server" localhost:50051
```

### HTTP API

- `GET /` - Basic info
- `GET /health` - System health
- `GET /nodes` - List nodes
- `GET /status` - All statuses

## Configuration

### Thresholds (in status_calculator.cpp)
```cpp
// TODO: Make these configurable via file
static constexpr double CPU_WARNING_THRESHOLD = 80.0;
static constexpr double CPU_CRITICAL_THRESHOLD = 95.0;
// ... etc
```

## Testing

```bash
# Run tests (when they work)
./monitoring_tests

# Debug mode
cmake -DCMAKE_BUILD_TYPE=Debug ..
```

## Troubleshooting

### Common Issues
1. **Connection failed**: Collector not running or wrong port
2. **Build errors**: Missing dependencies
3. **Memory leak**: TODO: fix the cleanup logic
4. **HTTP crashes**: TODO: add proper error handling

## TODO List

- [ ] Fix memory leak in collector
- [ ] Make thresholds configurable
- [ ] Add proper error handling
- [ ] Fix HTTP server crashes
- [ ] Add more tests
- [ ] Better logging
- [ ] Web dashboard (maybe)

## License

MIT License - feel free to use and modify

