# Architecture Documentation

## System Overview

The Distributed Monitoring System is designed as a scalable, high-performance monitoring solution that collects telemetry data from multiple agents and provides centralized monitoring capabilities through a collector service.

## Core Components

### 1. Agent (`src/agent/`)

The Agent is responsible for collecting system metrics and transmitting them to the Collector.

#### Key Classes:
- **`Agent`**: Main agent class that orchestrates metric collection and communication
- **`MetricCollector`**: Collects system metrics (CPU, memory, custom health)
- **`GrpcClient`**: Handles communication with the Collector

#### Responsibilities:
- Periodic metric collection (default: every 2 seconds)
- Heartbeat transmission (default: every 10 seconds)
- Node registration with Collector
- Graceful shutdown handling

#### Threading Model:
- Main thread: Control and coordination
- Collection thread: Periodic metric collection
- Heartbeat thread: Periodic heartbeat transmission

### 2. Collector (`src/collector/`)

The Collector is the central component that receives, processes, and stores metrics from agents.

#### Key Classes:
- **`Collector`**: Main collector class managing nodes and statuses
- **`StatusCalculator`**: Calculates node status based on metrics and thresholds
- **`ThresholdStrategy`**: Strategy pattern for different threshold algorithms
- **`MetricProcessor`**: Template method pattern for metric processing pipeline

#### Responsibilities:
- Receiving metrics from agents via gRPC
- Calculating node status based on configurable thresholds
- Storing status history (limited to last 100 per node)
- Providing HTTP API for status queries
- Managing node lifecycle (registration, heartbeat, cleanup)
- Observer pattern notifications for status changes

#### Threading Model:
- Main thread: HTTP server and coordination
- gRPC thread pool: Handles incoming gRPC requests
- Cleanup thread: Removes stale nodes (every 30 seconds)

### 3. Shared Components (`src/shared/`)

Common domain models and utilities used by both Agent and Collector.

#### Key Classes:
- **`Metric`**: Represents a single metric measurement
- **`Node`**: Represents a monitored node/agent
- **`Status`**: Represents the calculated status of a node
- **`Serialization`**: Handles protobuf serialization/deserialization

### 4. Infrastructure (`src/infra/`)

Communication and server infrastructure components.

#### Key Classes:
- **`GrpcServer`**: gRPC server implementation
- **`GrpcClient`**: gRPC client implementation
- **`HttpServer`**: HTTP server for REST API

## Design Patterns

### 1. Observer Pattern

**Purpose**: Decouple status change notifications from the core monitoring logic.

**Implementation**:
```cpp
class StatusObserver {
public:
  virtual void onStatusChanged(const Status& status) = 0;
};

class Collector {
  void addObserver(std::shared_ptr<StatusObserver> observer);
  void notifyObservers(const Status& status);
};
```

**Benefits**:
- Easy to add new notification targets (email, Slack, etc.)
- Decoupled architecture
- Multiple observers can be registered

### 2. Strategy Pattern

**Purpose**: Allow different threshold calculation algorithms without changing the core logic.

**Implementation**:
```cpp
class ThresholdStrategy {
public:
  virtual StatusLevel calculateStatus(const std::map<std::string, double>& metrics) = 0;
  virtual std::string getStatusMessage(...) = 0;
};

class DefaultThresholdStrategy : public ThresholdStrategy {
  // CPU: 80% warning, 95% critical
  // Memory: 85% warning, 95% critical
  // Health: 0.7 warning, 0.3 critical
};
```

**Benefits**:
- Easy to add new threshold algorithms
- Runtime strategy switching
- Testable threshold logic

### 3. Template Method Pattern

**Purpose**: Define the metric processing pipeline while allowing customization of individual steps.

**Implementation**:
```cpp
class MetricProcessor {
public:
  std::unique_ptr<Status> processMetrics(...) {
    preProcess(node_id, metrics);
    auto status = calculateStatus(node_id, metrics);
    postProcess(*status);
    return status;
  }
  
protected:
  virtual void preProcess(...) {}
  virtual std::unique_ptr<Status> calculateStatus(...) = 0;
  virtual void postProcess(const Status& status) {}
};
```

**Benefits**:
- Consistent processing flow
- Extensible processing steps
- Easy to add logging, validation, etc.

## Communication Protocols

### gRPC Protocol

**Purpose**: High-performance, language-agnostic communication between agents and collector.

**Service Definition**:
```protobuf
service MonitoringService {
  rpc SendMetrics(MetricCollection) returns (CollectorResponse);
  rpc GetStatus(StatusQuery) returns (StatusResponse);
  rpc RegisterNode(Node) returns (CollectorResponse);
  rpc Heartbeat(Node) returns (CollectorResponse);
}
```

**Benefits**:
- High performance
- Language agnostic
- Built-in serialization
- Streaming support (future enhancement)

### HTTP REST API

**Purpose**: Easy integration with web dashboards and external monitoring tools.

**Endpoints**:
- `GET /health` - System health and statistics
- `GET /nodes` - List all registered nodes
- `GET /status` - Get all node statuses
- `GET /status/{node_id}` - Get status for specific node

**Response Format**: JSON with consistent structure

## Data Flow

### 1. Agent Startup
```
Agent → RegisterNode → Collector
Agent → Start Collection Thread
Agent → Start Heartbeat Thread
```

### 2. Metric Collection
```
Collection Thread → Collect Metrics → Send via gRPC → Collector
Collector → Process Metrics → Calculate Status → Store Status → Notify Observers
```

### 3. Status Query
```
Client → HTTP GET /status → Collector → Return JSON Response
```

### 4. Node Cleanup
```
Cleanup Thread → Check Stale Nodes → Remove Stale Nodes
```

## Concurrency Model

### Thread Safety
- All shared data structures are protected by mutexes
- Atomic operations for simple flags
- Lock-free operations where possible

### Threading Strategy
- **Agent**: 3 threads (main, collection, heartbeat)
- **Collector**: Thread pool for gRPC + cleanup thread
- **HTTP Server**: Single-threaded with async I/O

### Synchronization
- `std::mutex` for shared data structures
- `std::atomic` for simple flags
- `std::lock_guard` for automatic lock management

## Performance Considerations

### Memory Management
- Status history limited to 100 entries per node
- Automatic cleanup of stale nodes
- Smart pointers for automatic memory management

### Network Optimization
- gRPC connection pooling
- Efficient protobuf serialization
- Minimal data transfer

### CPU Optimization
- Lock-free operations where possible
- Efficient data structures
- Minimal copying

## Scalability

### Horizontal Scaling
- Multiple collector instances
- Load balancing
- Database clustering (future)

### Vertical Scaling
- Multi-threaded processing
- Efficient algorithms
- Memory optimization

## Error Handling

### Agent Errors
- Connection failures: Automatic reconnection
- Metric collection errors: Logged and continued
- Graceful shutdown on signals

### Collector Errors
- Invalid metrics: Logged and rejected
- Node registration failures: Proper error responses
- Observer notification errors: Isolated and logged

## Configuration

### Agent Configuration
- Collection interval (default: 2s)
- Heartbeat interval (default: 10s)
- Collector address

### Collector Configuration
- gRPC server address
- HTTP server port
- Threshold values
- Cleanup intervals

## Testing Strategy

### Unit Tests
- Individual component testing
- Mock objects for dependencies
- Edge case coverage

### Integration Tests
- End-to-end communication testing
- Performance testing
- Load testing

### Test Coverage
- All public interfaces
- Error conditions
- Edge cases
- Performance benchmarks

## Future Enhancements

### Planned Features
1. **Database Persistence**: PostgreSQL/MySQL support
2. **Web Dashboard**: Real-time monitoring UI
3. **Alerting System**: Email/Slack notifications
4. **Metric Aggregation**: Rollup and aggregation
5. **Custom Plugins**: Extensible metric collection
6. **Load Balancing**: Multiple collector instances
7. **Authentication**: Security and access control
8. **Configuration Management**: Dynamic configuration

### Architecture Improvements
1. **Microservices**: Split into smaller services
2. **Event Streaming**: Kafka/RabbitMQ integration
3. **Service Mesh**: Istio/Linkerd integration
4. **Container Orchestration**: Kubernetes support
5. **Observability**: Distributed tracing and metrics

